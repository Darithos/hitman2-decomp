// Differential test: FUN_00598aa0 (0x00598AA0, two stack arguments, RET 8) against the original code: this[0x24] = a1 ; this[0x28] = a2 ; EAX = this->0x00598A00() (thiscall, no stack
// argument, plain RET; mocked at its call site 0x00598AAE, logs ECX, returns a scripted EAX). The full EAX and the post-state are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00598aa0.cpp"

LAB_TEST(0x00598AA0, 22, FUN_00598aa0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00598AA0;
    lab::CallMocks cm;
    cm.mock(0x00598A00, (void*)&lab::MockU32<0x00598A00>::fn);
    cm.sites({0x00598AAE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00598aa0(self, nullptr, a1, a2); });
    }
}
