// FUN_005fa6a0 -- 0x005FA6A0 -- copy a parameter block into this (a settings record) and toggle the object on/off through vf21 / vf22 when the enable flag changes.
//
//   uint32_t __thiscall FUN_005fa6a0(void* this, void* a);     // RET 4, one stack argument (the parameter block); no caller found by xref (vtable slot only is not checked: convention from the asm:
//                                                              // ECX read first, `ret 4`)
//
//   [this+0x25] = [a+0x10] ; [this+0x2d] = [a+0x14] ;
//   b = ([a+0x18] != 0) ; [this+0x67] = b ; if ([this+0x21]) [[this+0x21]+0x47] = b ;       // the pointer [this+0x21] is read twice (before and after the [a+0x1c] load)
//   [this+0x4d] = [a+0x1c] ; if ([this+0x21]) [[this+0x21]+0x47] = [this+0x67] ;
//   [this+0x35] = [a+0x28] ; [this+0x39] = [a+0x2c] ; [this+0x3d] = [a+0x30] ; [this+0x41] = [a+0x34] ; [this+0x45] = [a+0x24] ;
//   flag = [this+0x65] (byte) ;
//   if ([a+0xc] != 0) { if (flag == 0) { [this+0x65] = 1 ; return this.vf22() ; } }            // call [vt+0x58]: slot 22 (the vtable pointer is [this]; stored vtable of the class not identified)
//   else if (flag != 0) { [this+0x65] = 0 ; return this.vf21() ; }                             // call [vt+0x54]: slot 21
//   return (a & 0xFFFFFF00) | flag ;                                                           // EAX = a with only AL replaced by `mov al,[ecx+0x65]`
//
// EAX (R1 / callee-EAX): the two virtual calls end in `RET`/`RET 4`, their result stays in EAX; EAX at the vf22 call is the vtable pointer (`mov eax,[ecx]`), at the vf21 call it is
// (a & 0xFFFFFF00) | flag (EAX = a, AL = flag, the vtable goes through EDX). Both calls therefore go through naked preload thunks that enter the callee with the original's EAX.
// The calls push nothing: the slot targets must pop 0 for a correct original (receiver class unknown: the central audit decides; the wide pop sets of the slots are noise).
// Verified in the function lab (tests/lab/FUN_005fa6a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,this ; mov eax,[ecx] ; call [eax+0x58]   (EAX = vtable pointer at the call)
__declspec(naked) uint32_t __stdcall A6A0_Call22(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x58]
        ret  4
    }
}
// mov ecx,this ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+0x54]   (EAX = (a & 0xFFFFFF00) | flag at the call)
__declspec(naked) uint32_t __stdcall A6A0_Call21(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0x54]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005fa6a0(void* self, void* /*edx*/, void* a) {
    h2::wr<uint32_t>(self, 0x25, h2::rd<uint32_t>(a, 0x10));
    h2::wr<uint32_t>(self, 0x2d, h2::rd<uint32_t>(a, 0x14));
    const uint8_t b = h2::rd<uint32_t>(a, 0x18) != 0u ? 1u : 0u;
    void* sub = h2::rdp(self, 0x21);
    h2::wr<uint8_t>(self, 0x67, b);
    if (sub != nullptr) h2::wr<uint8_t>(sub, 0x47, b);
    sub = h2::rdp(self, 0x21);
    h2::wr<uint32_t>(self, 0x4d, h2::rd<uint32_t>(a, 0x1c));
    if (sub != nullptr) h2::wr<uint8_t>(sub, 0x47, h2::rd<uint8_t>(self, 0x67));
    h2::wr<uint32_t>(self, 0x35, h2::rd<uint32_t>(a, 0x28));
    h2::wr<uint32_t>(self, 0x39, h2::rd<uint32_t>(a, 0x2c));
    h2::wr<uint32_t>(self, 0x3d, h2::rd<uint32_t>(a, 0x30));
    h2::wr<uint32_t>(self, 0x41, h2::rd<uint32_t>(a, 0x34));
    h2::wr<uint32_t>(self, 0x45, h2::rd<uint32_t>(a, 0x24));
    const uint8_t flag = h2::rd<uint8_t>(self, 0x65);
    const uint32_t eaxA = (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a)) & 0xFFFFFF00u) | flag;
    if (h2::rd<uint32_t>(a, 0xc) != 0u) {
        if (flag == 0) {
            h2::wr<uint8_t>(self, 0x65, 1u);
            return A6A0_Call22(self);
        }
    } else if (flag != 0) {
        h2::wr<uint8_t>(self, 0x65, 0u);
        return A6A0_Call21(self, eaxA);
    }
    return eaxA;
}

} // namespace h2::impl
