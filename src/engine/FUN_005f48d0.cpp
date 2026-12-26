// FUN_005f48d0 -- 0x005F48D0 -- sound object: set the "stop requested" byte, call vf11(1), then drive the COM-style interface at this+0x63CA (slot 13, then slot 12 with a flag taken from the
// low byte of the argument); when the slot-12 call returns non-zero, report the error code through 0x005FC2E0 (sound.cpp).
//
//   uint32_t __thiscall FUN_005f48d0(void* this, uint32_t a1);   // RET 4; EAX = 0 when the slot-12 call returned 0, else the EAX of 0x005FC2E0 in full
//
//   byte [this+0x66] = 1;
//   this.vf11(1);                                      // call [vtbl+0x2C], one stack argument, ECX = this (result ignored); stored vtable of this: not identified (the class has several constructors)
//   o = [this+0x63CA];  COM(o, vtbl+0x34)(o, 0);       // ECX = o's VTABLE pointer, EAX = o at the call, stdcall, o + 1 argument (RET 8 inferred from the pushes); result kept in EAX
//   o = [this+0x63CA];                                 // re-read after the call
//   r = (a1 & 0xFF) ? COM(o, vtbl+0x30)(o, 0, 0, 1)    // EAX at the call = the slot-13 result
//                   : COM(o, vtbl+0x30)(o, 0, 0, 0);   // EAX at the call = the vtable pointer [o]
//   (in the first case EAX at the call is the slot-13 result with its AL replaced by a1's low byte: `mov al,[esp+8] ; test al,al`)
//   if (r != 0) return 0x005FC2E0(ECX = r, EDX = 0x0069DA38);   // register convention, plain RET, no stack argument; its EAX is returned in full
//   return 0;
//
// Callee-EAX rule: every call that reaches EAX goes through a naked thunk entering the callee exactly as the original (EAX as listed); 0x005FC2E0 is resolved through h2::resolveCall so the
// lab can mock it. 0x0069DA38 is the address of a global string passed through EDX (not accessed here). Verified in the function lab (tests/lab/FUN_005f48d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// stdcall(o): eax = o ; ecx = [o] ; push 0 ; push o ; call [ecx+0x34] ; ret 4
__declspec(naked) uint32_t __stdcall F48d0_Com34(void* /*o*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        mov  ecx, dword ptr [eax]
        push 0
        push eax
        call dword ptr [ecx + 0x34]
        ret  4
    }
}
// stdcall(o, eaxIn, flag): edx = [o] ; eax = eaxIn ; push flag, 0, 0, o ; call [edx+0x30] ; ret 12
__declspec(naked) uint32_t __stdcall F48d0_Com30(void* /*o*/, uint32_t /*eaxIn*/, uint32_t /*flag*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 12]
        push 0
        push 0
        push ecx
        call dword ptr [edx + 0x30]
        ret  12
    }
}
// stdcall(fn, eaxIn, edxIn): eax = eaxIn ; ecx = eax ; edx = edxIn ; call fn ; ret 12
__declspec(naked) uint32_t __stdcall F48d0_CallFC2E0(uintptr_t /*fn*/, uint32_t /*eaxIn*/, uint32_t /*edxIn*/) {
    __asm {
        mov  eax, dword ptr [esp + 8]
        mov  ecx, eax
        mov  edx, dword ptr [esp + 12]
        call dword ptr [esp + 4]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005f48d0(void* self, void* /*edx*/, uint32_t a1) {
    h2::wr<uint8_t>(self, 0x66, 1);
    h2::vcall<void>(self, 11, 1u);                                // vtbl+0x2C
    void* o = h2::rdp(self, 0x63CA);
    const uint32_t r34 = F48d0_Com34(o);
    void* o2 = h2::rdp(self, 0x63CA);
    uint32_t r;
    if ((a1 & 0xFFu) != 0u) r = F48d0_Com30(o2, (r34 & 0xFFFFFF00u) | (a1 & 0xFFu), 1u);   // `mov al,[esp+8]` overwrites AL of the slot-13 result
    else r = F48d0_Com30(o2, h2::rd<uint32_t>(o2, 0), 0u);
    if (r == 0u) return 0u;
    return F48d0_CallFC2E0(h2::resolveCall(0x005FC2E0), r, 0x0069DA38u);
}

} // namespace h2::impl
