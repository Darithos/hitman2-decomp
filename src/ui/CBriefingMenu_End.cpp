// CBriefingMenu_End -- 0x0052E1A0 (briefingmenu.cpp; referenced only from the CBriefingMenu vtable slot at 0x00659A9C) -- tell the input-actions object of the system interface
// (g_pSysInterface+0x1704, a ZInputActions) to call its slot 5 (RemoveActionMap) with the constant 0x00690974 (a .data address, the name/pointer of the action map).
//
//   uint32_t __thiscall CBriefingMenu_End(void* this);        // plain RET, no stack argument, ECX/EDX not read; EAX = the virtual call's EAX
//
//   sys = [0x006A8C64];                                        // g_pSysInterface (global POINTER, used unchecked)
//   obj = sys->0x1704;                                         // `mov ecx,[eax+0x1704]`
//   return obj->vf5(0x00690974);                               // `mov edx,[ecx] ; push 0x690974 ; call [edx+0x14]` : __thiscall, 1 stack argument (RET 4)
//
// Slot 5 of the ZInputActions vtable (0x0063B758) is RemoveActionMap 0x00408280 (RET 4, data/vtables_raw.json of the base class; the object at +0x1704 is that class, see
// FUN_00414090 / ZInputActions_CheckActionCheat). Callee-EAX: the callee may return without writing all of EAX, and EAX at the call is the SYSTEM-INTERFACE POINTER (`mov eax,[g]` is
// never overwritten before the call), so the call goes through a naked preload thunk with EAX = sys. The result of that call is this function's EAX.
// Verified in the function lab (tests/lab/CBriefingMenu_End.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall CBriefingMenu_End_Call1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall CBriefingMenu_End(void* /*self*/, void* /*edx*/) {
    const void* const sys = h2::gp(0x006A8C64);
    const void* const obj = h2::rdp(sys, 0x1704);
    // vtable of ZInputActions 0x0063B758: slot 5 = (0x0063B76C - 0x0063B758) / 4
    return CBriefingMenu_End_Call1(slotFn(obj, 5), ptrBits(obj), ptrBits(sys), ptrBits(h2::gaddr(0x00690974)));
}

} // namespace h2::impl
