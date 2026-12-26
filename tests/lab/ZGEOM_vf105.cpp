// Differential test: ZGEOM_vf105 (0x0043C8D0) against the original code, with mock vtables for this and the `maker` argument.
#include "lab.h"
#include "../../src/engine/ZGEOM_vf105.cpp"

LAB_TEST(0x0043C8D0, 90, ZGEOM_vf105) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0043C8D0;
    lab::MockVT vtThis, vtMaker;
    vtThis.set(9, (void*)&lab::MockZ<9>::fn);
    vtThis.set(104, (void*)&lab::MockBool<104, uint32_t, uint32_t>::fn);
    vtMaker.set(158, (void*)&lab::MockU32<158, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x40], maker[0x40], dflt[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(maker, sizeof maker);
    sc.add(dflt, sizeof dflt);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, maker, sizeof maker);
        lab::fill(c.rng, dflt, sizeof dflt);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(self, 0xC, dflt);
        lab::putp(maker, 0, vtMaker.slot);
        const uint32_t b = c.rng.u32();
        const uint32_t cc = (c.rng.below(3) == 0) ? 0u : c.rng.u32();      // 0 selects the default (this->0x4)
        const uint32_t d = (c.rng.below(3) == 0) ? 0u : c.rng.u32();       // 0 selects the default (*this->0xC)
        const uint32_t e = c.rng.u32();                                    // fifth (unused) stack dword
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, maker, b, cc, d, e); }, [&] { return h2::impl::ZGEOM_vf105(self, nullptr, maker, b, cc, d, e); });
    }
}
