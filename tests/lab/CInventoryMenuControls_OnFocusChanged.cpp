// Differential test: CInventoryMenuControls_OnFocusChanged (0x00547E80, __thiscall, two arguments, RET 8, writes its own argument slot) against the original. Mocked:
// 0x00424330 (RET 4: returns the control object or null), the control's slot 115 (one argument) and slot 188 (no argument) as NAKED pass-throughs that log their entry EAX (vf188
// returns an id in -1..20 most of the time, else its entry EAX), 0x004206E0 (RET 16), the window [this+0x6E] slot 71 (three arguments: a non-zero third argument is the address of
// the value and is logged by the value behind it), 0x0054C9D0 / 0x0054CC60 (__thiscall RET 8: NAKED pass-throughs of their entry EAX). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/CInventoryMenuControls_OnFocusChanged.cpp"

namespace {
uint8_t* T547E80_g = nullptr;
uint32_t T547E80_Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
void* __fastcall T547E80_M4330(void* ecx, void*, uint32_t a) {
    lab::rec(0x00424330, ecx, a);
    return (lab::ret32() % 5) ? (void*)T547E80_g : nullptr;
}
uint32_t __cdecl T547E80_H115(uint32_t eaxIn, void* self, uint32_t a) { lab::rec(115, self, a, eaxIn); return T547E80_Leak(eaxIn); }
__declspec(naked) void T547E80_M115() {         // one argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call T547E80_H115
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl T547E80_H188(uint32_t eaxIn, void* self) {
    lab::rec(188, self, eaxIn);
    const uint32_t r = lab::ret32();
    return (r % 8) ? (uint32_t)((int32_t)(r >> 8) % 22 - 1) : eaxIn;
}
__declspec(naked) void T547E80_M188() {         // no argument
    __asm {
        push ecx
        push eax
        call T547E80_H188
        add  esp, 8
        ret
    }
}
uint32_t __cdecl T547E80_H2(uint32_t eaxIn, uint32_t id, void* self, uint32_t a, uint32_t b) { lab::rec(id, self, a, b, eaxIn); return T547E80_Leak(eaxIn); }
__declspec(naked) void T547E80_MC9D0() {        // two arguments, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push 0x0054C9D0
        push eax
        call T547E80_H2
        add  esp, 20
        ret  8
    }
}
__declspec(naked) void T547E80_MCC60() {        // two arguments, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push 0x0054CC60
        push eax
        call T547E80_H2
        add  esp, 20
        ret  8
    }
}
uint32_t __fastcall T547E80_S71(void* self, void*, uint32_t a, uint32_t r, uint32_t c) {
    lab::rec(71, self, a, r, c == 0 ? 0xFFFFFFFFu : *(const uint32_t*)(uintptr_t)c);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00547E80, 587, CInventoryMenuControls_OnFocusChanged) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00547E80;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&T547E80_M4330);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x0054C9D0, (void*)&T547E80_MC9D0);
    cm.mock(0x0054CC60, (void*)&T547E80_MCC60);
    cm.sites({0x00547E95, 0x00547F16, 0x00547F39, 0x00547F43, 0x00547F82, 0x00547FA5, 0x00547FAF, 0x00547FDA, 0x00547FF8, 0x00548034, 0x00548090, 0x005480B3, 0x005480BD});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtG, vtWin;
    vtG.set(115, (void*)&T547E80_M115);
    vtG.set(188, (void*)&T547E80_M188);
    vtWin.set(71, (void*)&T547E80_S71);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t gobj[0x80], win[0x20];
    T547E80_g = gobj;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(gobj, sizeof gobj);
    sc.add(win, sizeof win);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, gobj, sizeof gobj);
        lab::fill(c.rng, win, sizeof win);
        sys.fill(c.rng);
        lab::putp(gobj, 0, vtG.slot);
        lab::putp(self, 0x6E, win);
        lab::putp(win, 0, vtWin.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::CInventoryMenuControls_OnFocusChanged(self, nullptr, a, b); });
    }
}
