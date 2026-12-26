// Differential test: CCutSequenceSoundEnvironment_LoadInit (0x00495C30, __thiscall, RET 4) against the original code. No globals. 0x00493F50 mocked __thiscall (1 stack arg, RET 4), 0x005C1330
// (three calls) and 0x005C1430 mocked __thiscall (ECX = a, no stack arg, full EAX). EAX = this+0x7A compared in full; the five written dwords are outputs. The path where this+0x7A equals the
// address of the stack argument cannot be driven (the stack slot is not known before the call): reported.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CCutSequenceSoundEnvironment_LoadInit.cpp"

LAB_TEST(0x00495C30, 85, CCutSequenceSoundEnvironment_LoadInit) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00495C30;
    lab::CallMocks cm;
    cm.mock(0x00493F50, (void*)&lab::MockU32<0x00493F50, uint32_t>::fn);
    cm.mock(0x005C1330, (void*)&lab::MockU32<0x005C1330>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.sites({0x00495C39, 0x00495C40, 0x00495C4A, 0x00495C57, 0x00495C64});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const a = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::CCutSequenceSoundEnvironment_LoadInit(self, nullptr, a); });
    }
}
