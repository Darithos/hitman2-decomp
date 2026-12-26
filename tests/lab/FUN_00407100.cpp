// Differential test: FUN_00407100 (0x00407100, constructor) against the original code: __thiscall, three stack arguments (RET 0xC). The base constructor 0x005B33F0 is mocked (__thiscall, RET 8 = two stack
// arguments: a1, a2; the mock logs ECX and both arguments, so a wrongly forwarded third argument shows up). The function then stores the vtable 0x0063B744 at +0 and a3 at +0x104 and returns this (full EAX).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00407100.cpp"

LAB_TEST(0x00407100, 42, FUN_00407100) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00407100;
    lab::CallMocks cm;
    cm.mock(0x005B33F0, (void*)&lab::MockU32<0x005B33F0, uint32_t, uint32_t>::fn);
    cm.sites({0x0040710F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return reinterpret_cast<uint32_t>(original(self, a1, a2, a3)); },
                  [&] { return reinterpret_cast<uint32_t>(h2::impl::FUN_00407100(self, nullptr, a1, a2, a3)); });
    }
}
