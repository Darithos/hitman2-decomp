// Differential test: FUN_00543020 (0x00543020) against the original code. 0x0042BE00 (__thiscall on the argument object, one stack argument = the zero-extended byte this+0x76, RET 4,
// writes all of EAX) is mocked at its call site 0x00543033 by MockU32 (random full EAX). The flag dword this+8 is random (bit 6 is cleared); this+0x76 is random, so the byte (and its
// zero extension) shows in the call log. EAX = (callee result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00543020.cpp"

LAB_TEST(0x00543020, 29, FUN_00543020) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00543020;
    lab::CallMocks cm;
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.sites({0x00543033});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t arg[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_00543020(self, nullptr, arg); });
    }
}
