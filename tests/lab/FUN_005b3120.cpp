// Differential test: FUN_005b3120 (0x005B3120) against the original code. __thiscall constructor, RET 4, EAX = this (compared in full). Only the LOW BYTE of the argument decides whether
// the initialiser 0x005B3340 (thiscall, no stack argument, mocked at its call site) runs: arguments with a zero low byte and non-zero upper bytes are driven.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b3120.cpp"

LAB_TEST(0x005B3120, 35, FUN_005b3120) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B3120;
    lab::CallMocks cm;
    cm.mock(0x005B3340, (void*)&lab::MockU32<0x005B3340>::fn);
    cm.sites({0x005B3138});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a = c.rng.u32();
        if (c.rng.below(3) == 0) a &= 0xFFFFFF00u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005b3120(self, nullptr, a); });
    }
}
