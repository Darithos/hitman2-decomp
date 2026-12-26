// Differential test: FUN_005e6800 (0x005E6800) against the original code: __thiscall (this, a1, a2), RET 8. Saves [this+0x94] / [this+0x98] into [this+0x9C] / [this+0xA0], stores a2 at this+0x12, calls
// 0x005E7880(this, a1) (__thiscall, one argument, mocked at 0x005E6829 with a full random EAX), stores the result at this+0x94, -1 at this+0xA and sets bit 7 of the byte at this+0x9B; EAX = the callee's result.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e6800.cpp"

LAB_TEST(0x005E6800, 70, FUN_005e6800) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005E6800;
    lab::CallMocks cm;
    cm.mock(0x005E7880, (void*)&lab::MockU32<0x005E7880, uint32_t>::fn);
    cm.sites({0x005E6829});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xB0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_005e6800(self, nullptr, a1, a2); });
    }
}
