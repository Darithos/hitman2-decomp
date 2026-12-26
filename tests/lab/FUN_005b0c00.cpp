// Differential test: FUN_005b0c00 (0x005B0C00) against the original code. __thiscall pass-through wrapper (ECX never written), RET 0xC; the direct call 0x005B10B0
// (thiscall, RET 0x10 = 4 stack arguments) is mocked: the log holds ECX and all four arguments, EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b0c00.cpp"

LAB_TEST(0x005B0C00, 25, FUN_005b0c00) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B0C00;
    lab::CallMocks cm;
    cm.mock(0x005B10B0, (void*)&lab::MockU32<0x005B10B0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005B0C11});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), d = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, d); }, [&] { return h2::impl::FUN_005b0c00(self, nullptr, a, b, d); });
    }
}
