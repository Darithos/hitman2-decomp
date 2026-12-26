// Differential test: ZGEOM_vf073 (0x0043E4F0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h). The direct call 0x00424330 returns null or one of two
// mock objects (full EAX). Virtual slot 74 of the returned object (the call whose result is EAX) is a naked mock that sometimes returns its ENTRY EAX unchanged (= obj in the original)
// or writes only AL (callee-EAX), so the reimplementation must preload EAX like the original.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf073.cpp"

namespace {
uint32_t __cdecl H74(void* ecxv, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(74, ecxv, a, b, d);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    if (r & 2) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFF);   // writes only AL
    return lab::ret32();
}
__declspec(naked) void M74() {                                     // __thiscall(ecx, 3 stack args), RET 12: H74(ecx, eax, a, b, c)
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H74
        add  esp, 20
        ret  12
    }
}
}

LAB_TEST(0x0043E4F0, 54, ZGEOM_vf073) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0043E4F0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x0043E504});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(74, (void*)&M74);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    lab::g_retPtrs = {nullptr, objA, objB};
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::putp(objA, 0, vt.slot);
        lab::putp(objB, 0, vt.slot);
        sys.fill(c.rng);
        const uint32_t ref = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref, a2, a3); }, [&] { return h2::impl::ZGEOM_vf073(self, nullptr, ref, a2, a3); });
    }
}
