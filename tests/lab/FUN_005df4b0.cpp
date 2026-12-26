// Differential test: FUN_005df4b0 (0x005DF4B0, __thiscall, no argument, plain RET) against the original code. 0x005EA420 (__thiscall, no stack argument, writes all of EAX) is mocked at both call
// sites: the log records ECX (this+0x10, this+0x2C) and each call returns a random full EAX; ([this+8]-[this+4]+5) + both results is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005df4b0.cpp"

LAB_TEST(0x005DF4B0, 38, FUN_005df4b0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005DF4B0;
    lab::CallMocks cm;
    cm.mock(0x005EA420, (void*)&lab::MockU32<0x005EA420>::fn);
    cm.sites({0x005DF4C2, 0x005DF4CC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i % 7 == 0) { lab::put32(self, 4, 0u); }
        if (i % 11 == 0) { lab::put32(self, 8, 0xFFFFFFFFu); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005df4b0(self, nullptr); });
    }
}
