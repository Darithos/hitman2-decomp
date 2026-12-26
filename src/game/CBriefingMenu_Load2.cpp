// CBriefingMenu_Load2 -- 0x0052E7A0 (briefingmenu.cpp; referenced only from the CBriefingMenu vtable slot at 0x00659A44) -- tell the input-actions object of the system interface
// (g_pSysInterface+0x1704, a ZInputActions) to call its slot 3 (AddActionMap) with (0x006AFE60, 0x00690974, 0): two .data addresses and a zero.
//
//   uint32_t __thiscall CBriefingMenu_Load2(void* this);      // plain RET, no stack argument, ECX/EDX not read; EAX = the virtual call's EAX
//
//   sys = [0x006A8C64];                                        // g_pSysInterface (global POINTER, used unchecked)
//   obj = sys->0x1704;
//   return obj->vf3(0x006AFE60, 0x00690974, 0);                // `push 0 ; push 0x690974 ; push 0x6AFE60 ; call [edx+0xC]` : __thiscall, 3 stack arguments (RET 0xC)
//
// Slot 3 of the ZInputActions vtable (0x0063B758; slot at 0x0063B764) is AddActionMap 0x00408190 (RET 0xC, three arguments: read in its asm). Callee-EAX: EAX at the call is the
// SYSTEM-INTERFACE POINTER (`mov eax,[g]` is not overwritten before the call), so the call goes through a naked preload thunk; the call's result is this function's EAX.
// Verified in the function lab (tests/lab/CBriefingMenu_Load2.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// push a3 ; push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with THREE stack arguments (RET 12) that may return without writing EAX
__declspec(naked) uint32_t __stdcall CBriefingMenu_Load2_Call3(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  edx, [esp + 16]
        mov  ecx, [esp + 20]
        mov  eax, [esp + 24]
        call edx
        ret  24
    }
}
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall CBriefingMenu_Load2(void* /*self*/, void* /*edx*/) {
    const void* const sys = h2::gp(0x006A8C64);
    const void* const obj = h2::rdp(sys, 0x1704);
    // vtable of ZInputActions 0x0063B758: slot 3 = (0x0063B764 - 0x0063B758) / 4
    return CBriefingMenu_Load2_Call3(slotFn(obj, 3), ptrBits(obj), ptrBits(sys), ptrBits(h2::gaddr(0x006AFE60)), ptrBits(h2::gaddr(0x00690974)), 0u);
}

} // namespace h2::impl
