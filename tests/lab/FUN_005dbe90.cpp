// Differential test: FUN_005dbe90 (0x005DBE90) against the original code: tree iterator ++ (right child at +9, left +5, parent +1). __thiscall, ECX = the iterator cell (its dword 0 is the current node),
// no stack argument, plain RET; EAX = the last node pointer loaded (full EAX compared). A random binary tree of up to 11 nodes plus a header node (header.parent = root, root.parent = header, header.left /
// header.right = random real nodes, as a std::map header) is built in one arena; the iterator starts at a random node (header included): right child + leftmost descent, climbing while the node is a right
// child (header wrap-around included), and the header special case `[[it]+9] == parent`. The original starts its climbing loop with a `lea esp,[esp]` filler (pad 005DBEB9, executed).
#include "lab.h"
#include "../../src/engine/FUN_005dbe90.cpp"

namespace {
constexpr int kNN = 12;
constexpr uint32_t kNS = 0x20;
alignas(16) uint8_t g_arena[kNN * kNS];
alignas(16) uint8_t g_it[16];
uint8_t* NodeP(int i) { return g_arena + i * kNS; }
uint32_t PtrOf(int i) { return (uint32_t)(uintptr_t)NodeP(i); }
int IndexOf(uint32_t p) { return (int)((p - (uint32_t)(uintptr_t)g_arena) / kNS); }
// header = node 0; real tree = nodes 1..cnt (random shape, consistent parent links); header.parent = root, root.parent = header; header.left / header.right = random real nodes. Returns cnt.
int BuildTree(lab::Rng& r) {
    lab::fill(r, g_arena, sizeof g_arena);
    const int cnt = 1 + (int)r.below(kNN - 1);
    for (int i = 0; i < kNN; ++i) { lab::put32(NodeP(i), 1, 0); lab::put32(NodeP(i), 5, 0); lab::put32(NodeP(i), 9, 0); }
    lab::put32(NodeP(1), 1, PtrOf(0));
    for (int k = 2; k <= cnt; ++k) {
        int cur = 1;
        for (;;) {
            const uint32_t off = r.coin() ? 5u : 9u;
            const uint32_t ch = lab::get32(NodeP(cur), off);
            if (ch == 0) { lab::put32(NodeP(cur), off, PtrOf(k)); lab::put32(NodeP(k), 1, PtrOf(cur)); break; }
            cur = IndexOf(ch);
        }
    }
    lab::put32(NodeP(0), 1, PtrOf(1));
    lab::put32(NodeP(0), 5, PtrOf(1 + (int)r.below(cnt)));
    lab::put32(NodeP(0), 9, PtrOf(1 + (int)r.below(cnt)));
    for (int i = 0; i < kNN; ++i) NodeP(i)[0] = (uint8_t)(r.below(3) == 0 ? 0 : 1);
    return cnt;
}
}

LAB_TEST(0x005DBE90, 70, FUN_005dbe90) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x005DBE90;
    lab::Scene sc;
    sc.add(g_arena, sizeof g_arena);
    sc.add(g_it, sizeof g_it);
    for (int i = 0; i < 6000; ++i) {
        const int cnt = BuildTree(c.rng);
        lab::fill(c.rng, g_it, sizeof g_it);
        int start = (c.rng.below(5) == 0) ? 0 : 1 + (int)c.rng.below(cnt);
        if (c.rng.below(4) == 0) {                          // bias: the right-most real node (climbing to the header)
            start = 1;
            while (lab::get32(NodeP(start), 9) != 0) start = IndexOf(lab::get32(NodeP(start), 9));
        }
        lab::put32(g_it, 0, PtrOf(start));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_it); }, [&] { return h2::impl::FUN_005dbe90(g_it, nullptr); });
    }
}
