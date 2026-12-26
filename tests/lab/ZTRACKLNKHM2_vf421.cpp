// Differential test: ZTRACKLNKHM2_vf421 (0x00509720) against the original code, with a mock vtable for slot 62.
// EAX at the RET: (entry EAX & 0xFFFFFF00) | new byte when bit 1 is set (the original is called through lab::EaxThunk with a random K, the reimplementation gets the same K
// as entryEax), else the result of the vf62 call (MockU32: scripted full 32-bit value). All 32 bits are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZTRACKLNKHM2_vf421.cpp"

LAB_TEST(0x00509720, 43, ZTRACKLNKHM2_vf421) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00509720);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(62, (void*)&lab::MockU32<62, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x7B0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t flag = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::ZTRACKLNKHM2_vf421(self, k, flag); });
    }
}
