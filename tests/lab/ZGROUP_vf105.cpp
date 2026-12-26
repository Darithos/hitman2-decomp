// Differential test: ZGROUP_vf105 (0x0043F9A0) against the original code. Lab v2: the base call 0x0043C8D0 (__thiscall, 5 stack args) is mocked
// (zero about half of the time, else a random non-zero value), the child calls go through a mock vtable (slot 105, 5 stack args).
// Node lists of 0..4 nodes in random order; children may be null, may have a null name (then "<NONAME>" at 0x00684A94 is passed) and
// each child's +0x0C points at a holder dword that is read for every child. EAX is the base result on every path.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_vf105.cpp"

LAB_TEST(0x0043F9A0, 109, ZGROUP_vf105) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);   // RET 0x14
    const Fn original = (Fn)0x0043F9A0;
    lab::MockVT vt;
    vt.set(105, (void*)&lab::MockU32<105, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x0043C8D0, (void*)&lab::MockZ<0x0043C8D0, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0043F9BC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t node[4][0x70];
    alignas(16) uint8_t child[4][0x40];
    alignas(16) uint8_t holder[4][0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& n : node) sc.add(n, sizeof n);
    for (auto& k : child) sc.add(k, sizeof k);
    for (auto& h : holder) sc.add(h, sizeof h);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& n : node) lab::fill(c.rng, n, sizeof n);
        for (auto& h : holder) lab::fill(c.rng, h, sizeof h);
        for (int k = 0; k < 4; ++k) {
            lab::fill(c.rng, child[k], sizeof child[k]);
            lab::putp(child[k], 0, vt.slot);
            lab::putp(child[k], 0x0C, holder[c.rng.below(4)]);
            if (c.rng.below(3) == 0) lab::put32(child[k], 0x04, 0);                  // null name
        }
        int ord[4] = {0, 1, 2, 3};                                                    // random node order
        for (int k = 3; k > 0; --k) { const int j = (int)c.rng.below(k + 1); const int t = ord[k]; ord[k] = ord[j]; ord[j] = t; }
        const int cnt = (int)c.rng.below(5);                                          // 0..4 nodes in the list
        lab::putp(self, 0x50, cnt ? (void*)node[ord[0]] : nullptr);
        for (int j = 0; j < cnt; ++j) {
            lab::putp(node[ord[j]], 0x60, j + 1 < cnt ? (void*)node[ord[j + 1]] : nullptr);
            lab::putp(node[ord[j]], 0x54, c.rng.below(4) == 0 ? nullptr : (void*)child[c.rng.below(4)]);   // about 1/4 null children
        }
        uint32_t flag = c.rng.u32();                                                  // only the LOW BYTE decides
        switch (c.rng.below(6)) {
            case 0: flag = 0; break;
            case 1: flag = 1; break;
            case 2: flag = 0xFFFFFF00u; break;                                        // low byte zero, rest set: the flag is OFF
            case 3: flag = 0x00000100u; break;
            default: break;
        }
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, flag); },
                  [&] { return h2::impl::ZGROUP_vf105(self, nullptr, a1, a2, a3, a4, flag); });
    }
}
