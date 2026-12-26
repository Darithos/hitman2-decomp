// FUN_005198a0 -- 0x005198A0 -- ZHITMAN2 (caller 0x00518F47 in DualWeaponEquip): call this.vf309() and this.vf308(), then run the two weapon-slot updaters 0x005177D0(0) and 0x005178F0(0); EAX = the last one's.
//
//   uint32_t __thiscall FUN_005198a0(void* this);        // plain RET, no stack argument
//
//   r1 = this.vf309() ;                    // `mov eax,[esi] ; call [eax+0x4D4]`: no stack argument (slot target 0x00481070 = a thunk to a sub-object method), EAX = the vtable pointer at the call
//   r2 = this.vf308() ;                    // `mov edx,[esi] ; mov ecx,esi ; call [edx+0x4D0]`: no stack argument (0x00481060), EAX = r1 at the call; the vtable is re-read
//   r3 = 0x005177D0(this, 0) ;             // __thiscall, ONE stack argument (RET 4), EAX = r2 at the call
//   r4 = 0x005178F0(this, 0) ;             // __thiscall, ONE stack argument (RET 4), EAX = r3 at the call
//   return r4 ;
//
// EAX AT THE RET: the result of the last call (0x005178F0) untouched. Callee-EAX: 0x005178F0 (like 0x005177D0) ends in `mov al,1` / `xor al,al` (only AL) on most paths and in a call to
// 0x005192D0 on another, so bits 8..31 are the callee's entry EAX or its own; the two virtual calls' results never reach the final EAX except as the entry EAX of the next call. Every
// call in the chain therefore goes through a naked thunk that loads ECX and EAX like the original (EAX = the previous call's result), and the lab mocks are naked pass-throughs.
// Verified in the function lab (tests/lab/FUN_005198a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t bitsOf(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+off]   -- a virtual method with no stack argument that may return without writing EAX (EAX = eaxIn at the call).
__declspec(naked) uint32_t __stdcall F98A0_VCallEax0(uint32_t /*obj*/, uint32_t /*off*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  eax, [esp + 12]
        call dword ptr [edx]
        ret  12
    }
}
// push a0 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- an original __thiscall callee with ONE stack argument that may return without writing EAX.
__declspec(naked) uint32_t __stdcall F98A0_CallThisEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a0*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_005198a0(void* self, void* /*edx*/) {
    const uint32_t me = bitsOf(self);
    const uint32_t r1 = F98A0_VCallEax0(me, 0x4D4u, h2::rd<uint32_t>(self, 0));
    const uint32_t r2 = F98A0_VCallEax0(me, 0x4D0u, r1);
    const uint32_t r3 = F98A0_CallThisEax1(h2::resolveCall(0x005177D0), me, r2, 0u);
    return F98A0_CallThisEax1(h2::resolveCall(0x005178F0), me, r3, 0u);
}

} // namespace h2::impl
