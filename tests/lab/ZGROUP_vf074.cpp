// Differential test: ZGROUP_vf074 (0x0043F1B0) against the original code. Lab v2: the base thunk 0x0043E4E0 (__thiscall, 3 stack args) is mocked,
// the child calls go through a mock vtable (slot 74, 3 stack args). Node lists of 0..4 nodes in random order, with null children mixed in.
// EAX is the result of the last child call that was made, else the result of 0x0043E4E0.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_vf074.cpp"

LAB_TEST(0x0043F1B0, 65, ZGROUP_vf074) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // RET 0xC
    const Fn original = (Fn)0x0043F1B0;
    lab::MockVT vt;
    vt.set(74, (void*)&lab::MockU32<74, uint32_t, uint32_t, uint32_t>::fn);   // its result reaches EAX
    lab::CallMocks cm;
    cm.mock(0x0043E4E0, (void*)&lab::MockU32<0x0043E4E0, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0043F1C5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t node[4][0x70];
    alignas(16) uint8_t child[4][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& n : node) sc.add(n, sizeof n);
    for (auto& k : child) sc.add(k, sizeof k);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& n : node) lab::fill(c.rng, n, sizeof n);
        for (auto& k : child) { lab::fill(c.rng, k, sizeof k); lab::putp(k, 0, vt.slot); }
        int ord[4] = {0, 1, 2, 3};                                            // random node order
        for (int k = 3; k > 0; --k) { const int j = (int)c.rng.below(k + 1); const int t = ord[k]; ord[k] = ord[j]; ord[j] = t; }
        const int cnt = (int)c.rng.below(5);                                  // 0..4 nodes in the list
        lab::putp(self, 0x50, cnt ? (void*)node[ord[0]] : nullptr);
        for (int j = 0; j < cnt; ++j) {
            lab::putp(node[ord[j]], 0x60, j + 1 < cnt ? (void*)node[ord[j + 1]] : nullptr);
            lab::putp(node[ord[j]], 0x54, c.rng.below(3) == 0 ? nullptr : (void*)child[c.rng.below(4)]);   // about 1/3 null children
        }
        if (i % 7 == 0)                                                       // all children null: EAX stays the base result
            for (int j = 0; j < cnt; ++j) lab::putp(node[ord[j]], 0x54, nullptr);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), cc = c.rng.u32();     // distinct arguments: order matters for both the thunk and the children
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, cc); }, [&] { return h2::impl::ZGROUP_vf074(self, nullptr, a, b, cc); });
    }
}
