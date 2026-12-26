// Differential test: CCutSequenceSoundInRoot_LoadInit (0x004947F0, __thiscall, RET 4) against the original code. Global fixture g_pSysInterface (+0x98 = the engine object, ECX of the mocked
// 0x004206E0: 4 stack args, full EAX). 0x00493F50 mocked __thiscall (1 stack arg, RET 4), 0x005C1330 mocked __thiscall (ECX = a, no stack arg, result zero about a third of the time).
// EAX = the 0x004206E0 result in full; the flag byte (this+0x7A), the word (this+0x7B) and this+0x72 are outputs (self block compared; the three fields overlap each other's neighbours).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CCutSequenceSoundInRoot_LoadInit.cpp"

LAB_TEST(0x004947F0, 79, CCutSequenceSoundInRoot_LoadInit) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004947F0;
    lab::CallMocks cm;
    cm.mock(0x00493F50, (void*)&lab::MockU32<0x00493F50, uint32_t>::fn);
    cm.mock(0x005C1330, (void*)&lab::MockZ<0x005C1330>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004947F9, 0x00494800, 0x0049482A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        void* const a = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::CCutSequenceSoundInRoot_LoadInit(self, nullptr, a); });
    }
}
