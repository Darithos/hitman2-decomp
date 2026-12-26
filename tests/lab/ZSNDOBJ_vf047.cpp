// Differential test: ZSNDOBJ_vf047 (0x00454DE0), RET 4: `mov eax,[esp+4]; mov [esp+4],eax; jmp 0x0043D270` (tail call, E9 site 0x00454DE8).
//   0x0043D270  __thiscall(this, a), RET 4; it writes EAX on every path: MockU32 with one argument (random full EAX). The full 32-bit argument must reach the callee.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSNDOBJ_vf047.cpp"

LAB_TEST(0x00454DE0, 13, ZSNDOBJ_vf047) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00454DE0;
    lab::CallMocks cm;
    cm.mock(0x0043D270, (void*)&lab::MockU32<0x0043D270, uint32_t>::fn);
    cm.sites({0x00454DE8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZSNDOBJ_vf047(self, nullptr, a); });
    }
}
