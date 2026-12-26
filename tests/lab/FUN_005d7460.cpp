// Differential test: FUN_005d7460 (0x005D7460, __thiscall, no stack argument, plain RET) against the original code: clear() of a tree container. [this] = head node (+1 root, +5 leftmost, +9 rightmost), nodes
// (+1 parent, +5 left, +9 right, +0x19 object pointer: null in 1/3 of the nodes). A valid random binary tree of 0..5 nodes is built per iteration (the successor walk of the original needs a consistent tree: the
// root's parent is the head). [this+4] = count (0 in 1/4 of the runs: only the walk runs). Callees MOCKED at their call sites: 0x005D7520 (plain RET, ECX = object), 0x005F4400 (cdecl, 1 arg), 0x005DE030
// (RET 4, ECX = this), 0x005D6260 (plain RET, ECX = node+0xD), 0x005C93B0 (RET 8, ECX = this). The node memory stays (the mocks free nothing), so the left-chain destroy loop terminates on the tree's own left links.
// EAX = [this] (head pointer) after the reset path, or the zero count on the count == 0 path (compared in full). Padding `mov edi,edi` (0x005D746E, 2) and `lea ebx,[ebx]` (0x005D74AA, 6) executed.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d7460.cpp"

namespace {
uint32_t __cdecl t_delete(uint32_t p) { lab::rec(0x005F4400, nullptr, p); return lab::ret32(); }
}

LAB_TEST(0x005D7460, 185, FUN_005d7460) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x005D7460;
    lab::CallMocks cm;
    cm.mock(0x005D7520, (void*)&lab::MockU32<0x005D7520>::fn);
    cm.mock(0x005F4400, (void*)&t_delete);
    cm.mock(0x005DE030, (void*)&lab::MockU32<0x005DE030, uint32_t>::fn);
    cm.mock(0x005D6260, (void*)&lab::MockU32<0x005D6260>::fn);
    cm.mock(0x005C93B0, (void*)&lab::MockU32<0x005C93B0, uint32_t, uint32_t>::fn);
    cm.sites({0x005D7479, 0x005D747F, 0x005D74DB, 0x005D74E6, 0x005D74F0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t head[0x30];
    alignas(16) uint8_t nodes[5][0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(head, sizeof head);
    for (auto& n : nodes) sc.add(n, sizeof n);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, head, sizeof head);
        for (auto& n : nodes) lab::fill(c.rng, n, sizeof n);
        lab::putp(self, 0, head);
        lab::put32(self, 4, (c.rng.below(4) == 0) ? 0u : 1u + c.rng.below(5));
        const int n = (int)c.rng.below(6);
        // random keys (a permutation), BST insertion order 0..n-1
        int key[5] = {0, 1, 2, 3, 4};
        for (int j = 4; j > 0; --j) { const int r = (int)c.rng.below((uint32_t)j + 1); const int t = key[j]; key[j] = key[r]; key[r] = t; }
        int par[5], lft[5], rgt[5];
        for (int j = 0; j < 5; ++j) par[j] = lft[j] = rgt[j] = -1;
        int root = -1;
        for (int j = 0; j < n; ++j) {
            if (root < 0) { root = j; continue; }
            int cur = root;
            for (;;) {
                int& child = (key[j] < key[cur]) ? lft[cur] : rgt[cur];
                if (child < 0) { child = j; par[j] = cur; break; }
                cur = child;
            }
        }
        int mn = root, mx = root;
        while (mn >= 0 && lft[mn] >= 0) mn = lft[mn];
        while (mx >= 0 && rgt[mx] >= 0) mx = rgt[mx];
        for (int j = 0; j < n; ++j) {
            lab::putp(nodes[j], 1, par[j] >= 0 ? (void*)nodes[par[j]] : (void*)head);
            lab::put32(nodes[j], 5, lft[j] >= 0 ? (uint32_t)(uintptr_t)nodes[lft[j]] : 0u);
            lab::put32(nodes[j], 9, rgt[j] >= 0 ? (uint32_t)(uintptr_t)nodes[rgt[j]] : 0u);
            if (c.rng.below(3) == 0) lab::put32(nodes[j], 0x19, 0);
        }
        if (n == 0) {
            lab::put32(head, 1, 0);
            lab::putp(head, 5, head);
            lab::putp(head, 9, head);
        } else {
            lab::putp(head, 1, nodes[root]);
            lab::putp(head, 5, nodes[mn]);
            lab::putp(head, 9, nodes[mx]);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); },
                  [&] { return h2::impl::FUN_005d7460(self, nullptr); });
    }
}
