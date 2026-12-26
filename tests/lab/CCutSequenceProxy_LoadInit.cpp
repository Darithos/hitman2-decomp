// Differential test: CCutSequenceProxy_LoadInit (0x00496E70, __thiscall, RET 4) against the original code. Global fixture g_pSysInterface (+0x98 = the engine object, ECX of the mocked
// 0x004206E0, called twice with different strings/line numbers: 4 stack args, full EAX). 0x005C1430 mocked __thiscall (ECX = a, no stack arg, full EAX). EAX = the 0x005C1430 result in
// full; this+0x72 (word), this+0x74 (word) and this+0x76 (dword) are outputs.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CCutSequenceProxy_LoadInit.cpp"

LAB_TEST(0x00496E70, 94, CCutSequenceProxy_LoadInit) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00496E70;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.sites({0x00496E8F, 0x00496EB5, 0x00496EC2});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::CCutSequenceProxy_LoadInit(self, nullptr, a); });
    }
}
