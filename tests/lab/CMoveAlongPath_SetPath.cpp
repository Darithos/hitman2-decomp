// Differential test: CMoveAlongPath_SetPath (0x00597390, RET 8) against the original code. Global fixture: g_pSysInterface (0x006A8C64) -> block whose +0x98 holds the engine object (sysif.h).
// Direct callees mocked: 0x00424330 (__thiscall, ECX = the engine object, one argument = pathId, RET 4; MockZ: zero about half of the time, else random: it writes all of EAX) at the
// call site 0x005973A7, and 0x005972E0 (__thiscall, ECX = this, two arguments (r1, startArg), RET 8) at 0x005973B4: a NAKED mock that logs ECX, its ENTRY EAX (= r1) and both arguments and
// returns the entry EAX unchanged / with only AL replaced / random, because the real function returns its entry EAX when r1 is null. pathId == 0 skips everything (EAX = 0).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CMoveAlongPath_SetPath.cpp"

namespace {
uint32_t __cdecl H5972E0_597390(void* ecxIn, uint32_t eaxIn, uint32_t p1, uint32_t p2) {
    lab::rec(0x005972E0, ecxIn, p1, p2, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M5972E0_597390() {           // __thiscall, two stack arguments, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H5972E0_597390
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00597390, 45, CMoveAlongPath_SetPath) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00597390;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockZ<0x00424330, uint32_t>::fn);
    cm.mock(0x005972E0, (void*)&M5972E0_597390);
    cm.sites({0x005973A7, 0x005973B4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        uint32_t id = c.rng.u32();
        if ((i & 3) == 0) id = 0;                         // the null-id path: EAX = 0, nothing else happens
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, a2); }, [&] { return h2::impl::CMoveAlongPath_SetPath(self, nullptr, id, a2); });
    }
}
