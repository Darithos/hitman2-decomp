// FUN_004800a0 -- 0x004800A0 -- zlnkwhands.cpp (module guess; census r1225, no Ghidra function; referenced by the table at 0x0064ADEC (slot written by
// the function named in the census) and the .rdata dword at 0x0064AE08: a vtable slot, no direct caller): sets up the sub-object at this+4 from 8 argument
// dwords with five thiscall methods of its class.
//
//   uint32_t __thiscall FUN_004800a0(void* this, a1, a2, a3, a4, a5, a6, a7, a8);   // ECX = this (read first: `lea esi,[ecx+4]`), RET 0x20
//
//   s = this+4;  0x0046FF10(s, a1);  0x0046FB50(s, a2, a3, 0);  0x0046FC90(s, {a5, a6, a7, a8} by value);
//   r = 0x0046FBC0(s, a4, 0);  return 0x0046FE20(s, 1);
//
// Callee pops from their own RET n: 0x0046FF10 RET 4, 0x0046FB50 RET 12, 0x0046FC90 RET 16 (the 16-byte struct copied below ESP), 0x0046FBC0 RET 8,
// 0x0046FE20 RET 4.
// EAX (callee-EAX rule): 0x0046FE20 writes only AL (`mov dl,[esp+4] ; mov al,[ecx] ; mov [ecx],dl ; ret 4`), so EAX = 0x0046FBC0's EAX in bits 8..31 +
// the old byte [s]. 0x0046FBC0 (208 bytes, not proven to write EAX on every path) is entered with EAX = a4 like the original (`mov eax,[esp+0x14] ;
// push eax`), and 0x0046FE20 with 0x0046FBC0's EAX, both through naked preload thunks (direct targets through a pushad resolver into a static).
// Verified in tests/lab/FUN_004800a0.cpp. Size 101 (0x004800A0..0x00480104). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t FUN_004800a0_tgt = 0;
uintptr_t __cdecl FUN_004800a0_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// pushad resolver: every register is preserved; the target lands in FUN_004800a0_tgt
__declspec(naked) void __stdcall FUN_004800a0_Res(uintptr_t /*a*/) {
    __asm {
        pushad
        push dword ptr [esp + 36]
        call FUN_004800a0_Resolve
        add  esp, 4
        mov  dword ptr [FUN_004800a0_tgt], eax
        popad
        ret  4
    }
}
// 0x0046FBC0(s, a, b) entered with ECX = s, EAX = eaxPre
__declspec(naked) uint32_t __fastcall FUN_004800a0_CallFBC0(void* /*s*/, uint32_t /*eaxPre*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        push 0x0046FBC0
        call FUN_004800a0_Res
        mov  eax, edx
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        call dword ptr [FUN_004800a0_tgt]
        ret  8
    }
}
// 0x0046FE20(s, a) entered with ECX = s, EAX = eaxPre
__declspec(naked) uint32_t __fastcall FUN_004800a0_CallFE20(void* /*s*/, uint32_t /*eaxPre*/, uint32_t /*a*/) {
    __asm {
        push 0x0046FE20
        call FUN_004800a0_Res
        mov  eax, edx
        push dword ptr [esp + 4]
        call dword ptr [FUN_004800a0_tgt]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_004800a0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7,
                                 uint32_t a8) {
    void* const s = (uint8_t*)self + 4;
    h2::callThis<uint32_t>(0x0046FF10, s, a1);
    h2::callThis<uint32_t>(0x0046FB50, s, a2, a3, 0u);
    h2::callThis<uint32_t>(0x0046FC90, s, a5, a6, a7, a8);
    const uint32_t r = FUN_004800a0_CallFBC0(s, a4, a4, 0u);
    return FUN_004800a0_CallFE20(s, r, 1u);
}

} // namespace h2::impl
