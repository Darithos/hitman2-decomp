// Differential test: ResourceCollection_Lookup (0x0042A870, free function, two stack arguments (path, table), RET 8; ECX / EDX are not inputs) against the original code.
// 0x006191A0 (__cdecl, three arguments (table string, path, n), a case-insensitive strncmp) is mocked at both call sites: it logs its arguments and returns a plain case-insensitive compare result (own code, no CRT),
// so the binary searches are meaningful. The test builds random name trees in the packed table format (sorted, nested sub-tables), then paths that follow the tree with random
// mutations (case changes, truncated / extended components, extra or leading / trailing slashes, unknown names, empty path). The return value (a pointer or 0) is compared in full.
#include "lab.h"
#include "callmock.h"
#include <algorithm>
#include <string>
#include <string.h>
#include "../../src/engine/ResourceCollection_Lookup.cpp"

namespace {
static int RL_Lower(int ch) { return (ch >= 'A' && ch <= 'Z') ? ch + 32 : ch; }
static int RL_Nicmp(const char* a, const char* b, uint32_t n) {            // own compare: no CRT call under the single-stepped original
    for (uint32_t i = 0; i < n; ++i) {
        const int x = RL_Lower((unsigned char)a[i]), y = RL_Lower((unsigned char)b[i]);
        if (x != y) return x < y ? -1 : 1;
        if (x == 0) return 0;
    }
    return 0;
}
static uint32_t __cdecl RL_Strncmp(const char* a, const char* b, uint32_t n) {
    lab::rec(0x006191A0, nullptr, a, b, n);
    return (uint32_t)RL_Nicmp(a, b, n);
}
struct RLNode {
    std::string name;
    std::vector<RLNode> kids;
};
static int RL_Cmp(const RLNode& a, const RLNode& b) { return RL_Nicmp(a.name.c_str(), b.name.c_str(), 64); }
static void RL_Build(lab::Rng& r, RLNode& node, int depth) {
    static const char* const kNames[] = {"a", "ab", "abc", "B", "bc", "c", "dir", "Dir2", "x", "file.txt", "FILE", "Zed", "m", "n"};
    const unsigned want = (depth == 0 ? 1 : 0) + r.below(depth >= 2 ? 3 : 5);
    for (unsigned i = 0; i < want; ++i) {
        RLNode k;
        k.name = kNames[r.below(sizeof kNames / sizeof kNames[0])];
        bool dup = false;
        for (const RLNode& o : node.kids) dup |= RL_Nicmp(o.name.c_str(), k.name.c_str(), 64) == 0;
        if (dup) continue;
        if (depth < 2 && r.below(2)) RL_Build(r, k, depth + 1);
        node.kids.push_back(k);
    }
    std::sort(node.kids.begin(), node.kids.end(), [](const RLNode& a, const RLNode& b) { return RL_Cmp(a, b) < 0; });
}
static std::vector<uint8_t> RL_Ser(const RLNode& node) {
    std::vector<uint8_t> strs;
    std::vector<uint32_t> offs;
    for (const RLNode& k : node.kids) {
        offs.push_back((uint32_t)strs.size());
        strs.insert(strs.end(), k.name.begin(), k.name.end());
        strs.push_back(0);
        std::vector<uint8_t> sub = RL_Ser(k);
        strs.insert(strs.end(), sub.begin(), sub.end());
    }
    std::vector<uint8_t> out;
    out.push_back((uint8_t)node.kids.size());
    for (size_t i = 1; i < offs.size(); ++i)
        for (int b = 0; b < 4; ++b) out.push_back((uint8_t)(offs[i] >> (8 * b)));
    out.insert(out.end(), strs.begin(), strs.end());
    return out;
}
} // namespace

LAB_TEST(0x0042A870, 278, ResourceCollection_Lookup) {
    typedef uint32_t(__stdcall * Fn)(const void*, const void*);
    const Fn original = (Fn)0x0042A870;
    lab::CallMocks cm;
    cm.mock(0x006191A0, (void*)&RL_Strncmp);
    cm.sites({0x0042A8E2, 0x0042A92E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t table[0x1000];
    alignas(16) static char path[0x100];
    lab::Scene sc;
    sc.add(table, sizeof table);
    sc.add(path, sizeof path);
    for (int i = 0; i < 6000; ++i) {
        RLNode root;
        RL_Build(c.rng, root, 0);
        const std::vector<uint8_t> bytes = RL_Ser(root);
        memset(table, 0x55, sizeof table);
        memcpy(table, bytes.data(), bytes.size() < sizeof table ? bytes.size() : sizeof table);
        // a path that follows the tree, then mutations
        std::string p;
        const RLNode* cur = &root;
        const unsigned lead = c.rng.below(4) == 0 ? 1 + c.rng.below(3) : 0;
        p.assign(lead, '/');
        const unsigned depthWanted = 1 + c.rng.below(3);
        // Intermediate components must name an entry exactly (the original continues into the bytes after `name + n + 1` without checking that the name ended there:
        // a prefix match followed by '/' would walk into the middle of a string). Only the LAST component is mutated freely (prefix, extension, unknown, empty).
        for (unsigned d = 0; d < depthWanted; ++d) {
            const bool last = (d + 1 == depthWanted) || cur->kids.empty();
            std::string comp;
            if (!cur->kids.empty() && (!last || c.rng.below(6) != 0)) {
                const RLNode& k = cur->kids[c.rng.below((uint32_t)cur->kids.size())];
                comp = k.name;
                cur = &k;
            } else {
                comp = c.rng.coin() ? "q" : "";
            }
            const unsigned mut = c.rng.below(8);
            if (last && mut == 0 && !comp.empty()) comp.pop_back();                 // truncated: prefix of an entry
            else if (last && mut == 1) comp += "z";                                 // extended
            else if (mut == 2) for (char& ch : comp) ch = (ch >= 'a' && ch <= 'z') ? (char)(ch - 32) : ch;
            else if (mut == 3) for (char& ch : comp) ch = (ch >= 'A' && ch <= 'Z') ? (char)(ch + 32) : ch;
            if (d) p += std::string(1 + (c.rng.below(5) == 0 ? c.rng.below(3) : 0), '/');
            p += comp;
            if (last) break;
        }
        if (c.rng.below(6) == 0) p += "/";
        if (c.rng.below(40) == 0) p.clear();
        memset(path, 0, sizeof path);
        memcpy(path, p.c_str(), p.size() + 1);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(path, table); }, [&] { return h2::impl::ResourceCollection_Lookup(nullptr, nullptr, (const uint8_t*)path, table); });
    }
}
