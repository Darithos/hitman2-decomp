// Differential test: FUN_005cd050 (0x005CD050): `r = this->vf2(key, 0); return r ? [r+0x11] : 0`. Slot 2 is a MockPtr with the two stack arguments the real target (0x005CC7B0, RET 8) pops; it returns
// null or one of two test nodes whose dword at +0x11 (unaligned) is random. EAX compared in full (0 on the null path); the call log shows ECX (= this), the key and the constant 0.
#include "lab.h"
#include "../../src/engine/FUN_005cd050.cpp"

LAB_TEST(0x005CD050, 27, FUN_005cd050) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005CD050;
    lab::MockVT vt;
    vt.set(2, (void*)&lab::MockPtr<2, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t nodeA[0x30];
    alignas(16) uint8_t nodeB[0x30];
    lab::g_retPtrs = {nodeA, nullptr, nodeB, nullptr};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(nodeA, sizeof nodeA);
    sc.add(nodeB, sizeof nodeB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, nodeA, sizeof nodeA);
        lab::fill(c.rng, nodeB, sizeof nodeB);
        lab::putp(self, 0, vt.slot);
        const uint32_t key = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_005cd050(self, nullptr, key); });
    }
    lab::g_retPtrs.clear();
}
