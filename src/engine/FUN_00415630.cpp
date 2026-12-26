// FUN_00415630 -- 0x00415630 -- is the character in CL white space? (' ', '\t', '\r', '\n'); a register-argument helper used by the string trimmers 0x004155E0 / 0x00415650 / 0x00415690.
//
//   uint32_t __fastcall FUN_00415630(uint32_t ecx, uint32_t entryEax);      // ECX = the character (only CL is read), no stack argument, plain RET; AL = 1 or 0
//
// al = (cl == 0x20) || (cl == 0x09) || (cl == 0x0D) || (cl == 0x0A);      // CMP CL,imm ... MOV AL,1 / SETZ AL
// return (entryEax & 0xFFFFFF00) | al;
//
// EAX AT THE RET: ONLY AL IS WRITTEN (`mov al,1` on three paths, `setz al` on the fourth, no `xor eax,eax` before): bits 8..31 are the CALLER's EAX. The function therefore takes
// `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX). Its callers (0x00415650, 0x00415690, 0x004155E0) only test AL, but 0x00415690 returns the whole EAX.
// Convention: custom register convention (a character in ECX, nothing on the stack), the same shape as a __thiscall method without stack arguments. Never writes ECX or EDX.
// Verified in the function lab (tests/lab/FUN_00415630.cpp), full EAX against a random entry EAX, random upper bits of ECX. Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_00415630(uint32_t ecx, uint32_t entryEax) {
    const uint32_t c = ecx & 0xFFu;
    const uint32_t al = (c == 0x20u || c == 0x09u || c == 0x0Du || c == 0x0Au) ? 1u : 0u;
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
