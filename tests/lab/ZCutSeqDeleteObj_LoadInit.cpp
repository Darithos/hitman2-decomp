// Differential test: ZCutSeqDeleteObj_LoadInit (0x00497120) against the original code. __thiscall(this, stream), RET 4. Two direct calls are mocked: 0x005C1330 (stream reader:
// __thiscall, no stack argument, ECX = the stream argument; returns zero about half of the time, else a random non-zero value) and 0x004206E0 (RegisterZMsg: __thiscall, RET 0x10, four
// arguments; random full EAX). The flag byte at this+0x74 (SETNZ) and the word at this+0x72 are compared, and so is the full EAX. Global fixture: g_pSysInterface via tests/lab/sysif.h.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZCutSeqDeleteObj_LoadInit.cpp"

LAB_TEST(0x00497120, 62, ZCutSeqDeleteObj_LoadInit) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00497120;
    lab::CallMocks cm;
    cm.mock(0x005C1330, (void*)&lab::MockZ<0x005C1330>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00497127, 0x00497151});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        void* const stream = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));      // only passed on (ECX of the mock)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZCutSeqDeleteObj_LoadInit(self, nullptr, stream); });
    }
}
