// Differential test: FUN_00404e30 (0x00404E30) against the original code (__thiscall, plain RET). Mocks:
//   0x005B3060  direct call (__thiscall, no stack argument): MockU32 logs ECX (must be g_pSysInterface+0x1814) and returns a random full EAX (the value then pushed).
//   slot 16 of this object's vtable (a MockVT at [this]): a NAKED mock, __thiscall with 1 stack argument (RET 4, like 0x00404E50, the slot-16 target of the tables 0x0063B5B0 /
//               0x0063B630), that logs ECX, the argument and the EAX it was entered with, and returns either that entry EAX unchanged (callee-EAX rule: a pass-through that only
//               matches when the reimplementation preloads EAX = the pushed value) or a random full EAX.
// Global fixture: 0x006A8C64 (tests/lab/sysif.h). Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00404e30.cpp"

namespace {
uint32_t __cdecl FUN_00404e30_H16(void* self, uint32_t arg, uint32_t eaxIn) {
    lab::rec(16, self, arg, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1u) ? eaxIn : lab::ret32();
}
__declspec(naked) void FUN_00404e30_M16() {         // __thiscall, 1 stack argument, RET 4
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call FUN_00404e30_H16
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00404E30, 31, FUN_00404e30) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00404E30;
    lab::CallMocks cm;
    cm.mock(0x005B3060, (void*)&lab::MockU32<0x005B3060>::fn);       // __thiscall, plain RET
    cm.sites({0x00404E41});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(16, (void*)&FUN_00404e30_M16);
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00404e30(self, nullptr); });
    }
}
