// Differential test: ZPathfinder3_Setup (0x00598F40, __thiscall, no stack argument, plain RET) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface) through lab::SysIf
// (the engine object at +0x98 is the ECX of the call). The direct call 0x004206E0 (__thiscall, 4 stack arguments, RET 0x10) is a NAKED pass-through mock: it logs ECX, its entry EAX
// (= the sysif pointer) and the four arguments, and returns the entry EAX unchanged / with only AX replaced / random, as the real callee (`mov ax,bx ; ret 0x10`) can. The word at
// this+0x90 and the full EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZPathfinder3_Setup.cpp"

namespace {
uint32_t __cdecl H4206E0(void* ecxv, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(0x004206E0, ecxv, eaxIn, a, b, c, d);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M4206E0() {                                  // __thiscall, 4 stack arguments, RET 0x10
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push eax
        push ecx
        call H4206E0
        add  esp, 24
        ret  16
    }
}
} // namespace

LAB_TEST(0x00598F40, 45, ZPathfinder3_Setup) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00598F40;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.sites({0x00598F5F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        sys.fill(c.rng);
        void* const self = obj[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPathfinder3_Setup(self, nullptr); });
    }
}
