// FUN_0054d5d0 -- 0x0054D5D0 -- if the system-interface flag byte +0x60 is set, tell the object at [g_pSysInterface+0x1704] (virtual slot 5, argument = the address of the .data item 0x00692980);
// otherwise return the system-interface pointer. (Source file mainmenu.cpp; vtable data 0x0065BEDC = slot 29 of the vtable 0x0065BE68, no direct caller.)
//
//   uint32_t __cdecl FUN_0054d5d0(void);     // plain RET, no stack argument, ECX/EDX not read before they are written; EAX: see below
//
//   sys = [0x006A8C64];                       // g_pSysInterface (pointer global, read unchecked)
//   if ([sys+0x60] == 0) return sys;          // `mov cl,[eax+0x60] ; test cl,cl ; jz ret`: EAX is still the g_pSysInterface value
//   obj = [sys+0x1704];  return obj->vf5(0x00692980);       // `mov eax,[ecx] ; push 0x692980 ; call [eax+0x14]`: __thiscall, ONE stack argument (RET 4), result stays in EAX
//
// Same slot-5 call as FUN_00490a30 (tests/lab/FUN_00490a30.cpp: the target takes one stack argument). Callee-EAX: the receiver's class is unknown (loaded pointer), so the call goes through a
// naked preload thunk that enters the callee with EAX = the vtable pointer (`mov eax,[ecx]`), like the original; the lab mock sometimes returns its entry EAX unchanged.
// Verified in the function lab (tests/lab/FUN_0054d5d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// push arg ; mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall FUN_0054d5d0_CallEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uintptr_t FUN_0054d5d0_slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
uint32_t FUN_0054d5d0_bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __cdecl FUN_0054d5d0() {
    const void* sys = h2::gp(0x006A8C64);
    if (h2::rd<uint8_t>(sys, 0x60) == 0) return FUN_0054d5d0_bits(sys);
    const void* obj = h2::rdp(sys, 0x1704);
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);                     // mov eax,[ecx]: EAX at the call = the vtable pointer
    return FUN_0054d5d0_CallEax1(FUN_0054d5d0_slotFn(obj, 5), FUN_0054d5d0_bits(obj), vt, FUN_0054d5d0_bits(h2::gaddr(0x00692980)));
}

} // namespace h2::impl
