// Differential test: FUN_005988f0 (0x005988F0, one float stack argument, RET 4) against the original code: v = (a1 == 0.0f) ? 80.0f : a1 (the x87 compare + `jp` parity test: equal only;
// NaN keeps a1), then 0x00598A20(25000.0f, 2000.0f, v) (thiscall, ECX = this, three stack arguments, RET 12; mocked at its call site 0x00598921, logs ECX and the three arguments, returns
// a scripted EAX). The full EAX (= the callee's) and the call log are compared. a1: +-0, tiny, NaNs (also signalling), infinities, random. FNLAB_PC 24/53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005988f0.cpp"

LAB_TEST(0x005988F0, 58, FUN_005988f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005988F0;
    lab::CallMocks cm;
    cm.mock(0x00598A20, (void*)&lab::MockU32<0x00598A20, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00598921});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a1;
        switch (c.rng.below(6)) {
            case 0: a1 = 0u; break;
            case 1: a1 = 0x80000000u; break;
            case 2: a1 = 0x00000001u | (c.rng.below(2) ? 0x80000000u : 0u); break;
            case 3: a1 = lab::specialF32(c.rng); break;
            default: a1 = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005988f0(self, nullptr, a1); });
    }
}
