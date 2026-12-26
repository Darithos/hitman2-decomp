// Differential test: FUN_004d0800 (0x004D0800) against the original code. Two callees are mocked at their call sites: 0x004CCDF0 (__thiscall, RET 16, ECX = this + 0x72, all four arguments logged:
// their order is part of the log) at 0x004D081A and 0x004CD0B0 (__thiscall, no stack argument, ECX = [[this+0x6E]+8]) at 0x004D0825. EAX = the last callee's result is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d0800.cpp"

LAB_TEST(0x004D0800, 46, FUN_004d0800) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004D0800;
    lab::CallMocks cm;
    cm.mock(0x004CCDF0, (void*)&lab::MockU32<0x004CCDF0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x004CD0B0, (void*)&lab::MockU32<0x004CD0B0>::fn);
    cm.sites({0x004D081A, 0x004D0825});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t inner[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(inner, sizeof inner);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, inner, sizeof inner);
        lab::putp(self, 0x6E, inner);
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1, a2, a3); }, [&] { return h2::impl::FUN_004d0800(self, nullptr, a0, a1, a2, a3); });
    }
}
