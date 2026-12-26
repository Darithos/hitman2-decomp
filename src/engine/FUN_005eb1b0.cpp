// FUN_005eb1b0 -- 0x005EB1B0 -- skip 0x14 bytes of the stream a1 (a1.vf2(0x14)) and hand a1 to FUN_005ee080 on this; returns true.
//
//   uint32_t __thiscall FUN_005eb1b0(void* this, void* a1);         // RET 4; vtable data reference only (0x006614AC, slot 43 of the class at 0x00661400); same first call as 0x005EE080
//
//   a1.vf2(0x14);                         // call [vt+8], ECX = a1, one stack argument (0x14); a1's class is unknown (a stream-like object)
//   FUN_005ee080(this, a1);               // direct call 0x005EE080: __thiscall, one stack argument, RET 4 (read from its asm)
//   mov al,1 ; return                     // only AL is written
// EAX AT THE RET: (EAX of 0x005EE080 at its return & 0xFFFFFF00) | 1. 0x005EE080 itself ends in `mov al,1` and may leave anything in bits 8..31; and the original's EAX AT THAT CALL is the
// vf2 result (nothing touches EAX between the two calls), which a callee could hand back untouched: both calls go through naked preload thunks (the vf2 slot is entered with EAX = a1's
// vtable pointer, 0x005EE080 with EAX = the vf2 result). No entryEax: EAX is overwritten at the first instruction.
// Verified in the function lab (tests/lab/FUN_005eb1b0.cpp): vf2 and 0x005EE080 are naked EAX pass-through mocks. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,a1 ; mov eax,[ecx] ; push 14h ; call [eax+8]   (EAX = a1's vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F5eb1b0_Call2(void* /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 14h
        call dword ptr [eax + 8]
        ret  4
    }
}
// mov edx,fn ; mov ecx,self ; mov eax,eaxIn ; push a1 ; call edx   (a __thiscall callee with one stack argument that may return without writing EAX)
__declspec(naked) uint32_t __stdcall F5eb1b0_CallEax1(uintptr_t /*fn*/, void* /*self*/, void* /*a1*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 16]
        push dword ptr [esp + 12]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_005eb1b0(void* self, void* /*edx*/, void* a1) {
    const uint32_t r1 = F5eb1b0_Call2(a1);
    const uint32_t r2 = F5eb1b0_CallEax1(h2::resolveCall(0x005EE080), self, a1, r1);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
