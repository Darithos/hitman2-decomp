// Differential test: FUN_005e6590 (0x005E6590, __thiscall, one stack argument, RET 4). Direct callees mocked: 0x005E9160 (thiscall RET 8, returns -1 about half of the time) and
// 0x005E7880 (thiscall RET 4, random full EAX). LIMIT: the real callees never run; 0x005E9160 is assumed to write EAX on every path (not read).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e6590.cpp"

namespace {
uint32_t __fastcall m9160(void* s, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005E9160, s, a, b);
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0xFFFFFFFFu : r;
}
}

LAB_TEST(0x005E6590, 65, FUN_005e6590) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E6590;
    lab::CallMocks cm;
    cm.mock(0x005E9160, (void*)&m9160);
    cm.mock(0x005E7880, (void*)&lab::MockU32<0x005E7880, uint32_t>::fn);
    cm.sites({0x005E65A2, 0x005E65C2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xB0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005e6590(self, nullptr, a1); });
    }
}
