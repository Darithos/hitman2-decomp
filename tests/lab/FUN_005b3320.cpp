// Differential test: FUN_005b3320 (0x005B3320, `mov ecx,[ecx+4]; jmp 0x005FCF90`) against the original code. The jump target is mocked at the jmp site (0x005B3323): __thiscall, no stack
// argument, plain RET, logs ECX (= [this+4]) and returns a random EAX (the real target writes all of EAX). EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b3320.cpp"

LAB_TEST(0x005B3320, 8, FUN_005b3320) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B3320;
    lab::CallMocks cm;
    cm.mock(0x005FCF90, (void*)&lab::MockU32<0x005FCF90>::fn);          // __thiscall, plain RET
    cm.sites({0x005B3323});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b3320(self, nullptr); });
    }
}
