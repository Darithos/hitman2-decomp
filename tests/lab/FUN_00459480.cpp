// Differential test: FUN_00459480 (0x00459480) against the original code. __thiscall with two stack arguments, RET 8; calls the base constructor 0x00458720 (__thiscall, two arguments, RET 8;
// mocked at 0x0045948F, the mock logs ECX and both arguments) and then clears / stores fields of `this` (0x4A0 bytes, random before). EAX = this, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00459480.cpp"

LAB_TEST(0x00459480, 98, FUN_00459480) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00459480;
    lab::CallMocks cm;
    cm.mock(0x00458720, (void*)&lab::MockU32<0x00458720, uint32_t, uint32_t>::fn);
    cm.sites({0x0045948F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x4A0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return (uint32_t)(uintptr_t)original(self, a1, a2); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_00459480(self, nullptr, a1, a2); });
    }
}
