// FUN_005f47e0 -- 0x005F47E0 -- sound object: forward six arguments (plus a trailing 0) to the COM-style slot 11 of the interface at this+0x63CA; when it returns non-zero, report the error code through
// 0x005FC2E0 (a 1171-byte error-text routine) and return false (sound.cpp).
//
//   uint32_t __thiscall FUN_005f47e0(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);   // RET 0x18; EAX = 1 when the call returned 0,
//                                                                          // else (0x005FC2E0's EAX & 0xFFFFFF00) (`xor al,al` writes only AL)
//
//   o = [this+0x63CA];
//   r = COM(o, vtbl+0x2C)(o, a1, a2, a3, a4, a5, a6, 0);     // ECX = the interface's VTABLE pointer, EAX = o at the call, stdcall: o and 7 arguments on the stack (RET 0x20 inferred from the push count)
//   if (r != 0) { 0x005FC2E0(ECX = r, EDX = 0x0069DA14);  return r2 & 0xFFFFFF00; }    // 0x005FC2E0: register convention (ECX and EDX are both read first), plain RET, no stack argument
//   return 1;                                                // `mov al,1` with EAX = r = 0
//
// Callee-EAX rule: both calls go through naked thunks entering the callee as the original does (slot 11: EAX = o, ECX = [o]; 0x005FC2E0: EAX = ECX = r, EDX = 0x0069DA14, resolved through
// h2::resolveCall so the lab can mock it); the upper 24 bits of the function's EAX come from 0x005FC2E0 (which may return without writing EAX). 0x0069DA14 is the address of a global string
// passed through EDX (not accessed here). Verified in the function lab (tests/lab/FUN_005f47e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// stdcall(o, a1..a6): eax = o ; ecx = [o] ; push 0, a6..a1, o ; call [ecx+0x2C] ; ret 0x1C
__declspec(naked) uint32_t __stdcall F47e0_ComCall(void* /*o*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/, uint32_t /*a5*/, uint32_t /*a6*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        mov  ecx, dword ptr [eax]
        push 0
        push dword ptr [esp + 0x20]
        push dword ptr [esp + 0x20]
        push dword ptr [esp + 0x20]
        push dword ptr [esp + 0x20]
        push dword ptr [esp + 0x20]
        push dword ptr [esp + 0x20]
        push eax
        call dword ptr [ecx + 0x2C]
        ret  0x1C
    }
}
// stdcall(fn, eaxIn, edxIn): eax = eaxIn ; ecx = eax ; edx = edxIn ; call fn ; ret 12
__declspec(naked) uint32_t __stdcall F47e0_CallFC2E0(uintptr_t /*fn*/, uint32_t /*eaxIn*/, uint32_t /*edxIn*/) {
    __asm {
        mov  eax, dword ptr [esp + 8]
        mov  ecx, eax
        mov  edx, dword ptr [esp + 12]
        call dword ptr [esp + 4]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005f47e0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    void* const o = h2::rdp(self, 0x63CA);
    const uint32_t r = F47e0_ComCall(o, a1, a2, a3, a4, a5, a6);
    if (r == 0u) return 1u;
    const uint32_t r2 = F47e0_CallFC2E0(h2::resolveCall(0x005FC2E0), r, 0x0069DA14u);
    return r2 & 0xFFFFFF00u;
}

} // namespace h2::impl
