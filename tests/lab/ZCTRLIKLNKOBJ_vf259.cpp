// Differential test: ZCTRLIKLNKOBJ_vf259 (0x0046F860) against the original code. EAX compared in full (32 bits).
#include "lab.h"
#include "../../src/engine/ZCTRLIKLNKOBJ_vf259.cpp"

LAB_TEST(0x0046F860, 7, ZCTRLIKLNKOBJ_vf259) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0046F860;
    alignas(16) static uint8_t self[0x5E00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i % 5 == 0) lab::put32(self, 0x1FD, (i & 8) ? 0u : ((i & 16) ? 0xFFFFFFFFu : 0x80000000u));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCTRLIKLNKOBJ_vf259(self, nullptr); });
    }
}
