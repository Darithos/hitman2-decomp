// Differential test: ZGEOM_vf056 (0x0043D1A0) against the original code. The direct callee 0x005BDC80 (thiscall, 5 stack arguments) is mocked: both sides log
// its `this` and every argument, so a wrong field offset, argument order or constant shows up as a MISMATCH. The full EAX (the callee's scripted result) is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf056.cpp"

LAB_TEST(0x0043D1A0, 33, ZGEOM_vf056) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0043D1A0;
    lab::CallMocks cm;
    cm.mock(0x005BDC80, (void*)&lab::MockU32<0x005BDC80, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0043D1B9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); }, [&] { return h2::impl::ZGEOM_vf056(self, nullptr, a1, a2, a3, a4); });
    }
}
