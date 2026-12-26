// Differential test: FUN_005df4e0 (0x005DF4E0, __thiscall, RET 4, one argument: the stream) against the original code. The stream's slots 11 (+0x2C, one stack argument) and 16 (+0x40, one stack
// argument) are mocked through a MockVT; 0x005EA430 (__thiscall, RET 8: stream and 0) is mocked at both call sites (writes all of EAX on every path in the real code, the mock returns a random
// full EAX). The call log checks the order, ECX (this+0x10 / this+0x2C), the arguments and [this]; the full EAX of the LAST call is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005df4e0.cpp"

LAB_TEST(0x005DF4E0, 56, FUN_005df4e0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005DF4E0;
    lab::CallMocks cm;
    cm.mock(0x005EA430, (void*)&lab::MockU32<0x005EA430, void*, uint32_t>::fn);
    cm.sites({0x005DF503, 0x005DF50E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(11, (void*)&lab::MockU32<11, uint32_t>::fn);
    vt.set(16, (void*)&lab::MockU32<16, uint32_t>::fn);
    alignas(16) uint8_t self[0x40], stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_005df4e0(self, nullptr, stream); });
    }
}
