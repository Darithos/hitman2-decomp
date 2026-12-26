// Differential test: ZCTRLIKLNKOBJ_vf257 (0x0046F850) against the original code. Dword getter at this+0x1F9: full EAX compared, object must be unchanged.
#include "lab.h"
#include "../../src/engine/ZCTRLIKLNKOBJ_vf257.cpp"

LAB_TEST(0x0046F850, 7, ZCTRLIKLNKOBJ_vf257) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0046F850;
    alignas(16) uint8_t self[0x230];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 0x1F9, c.rng.below(2) ? 0u : 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCTRLIKLNKOBJ_vf257(self, nullptr); });
    }
}
