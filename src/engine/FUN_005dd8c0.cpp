// FUN_005dd8c0 -- 0x005DD8C0 -- set or clear flag bit 5 in the byte at this+0x9B: with a non-zero (low byte of the) argument [this+0x9B] |= 0x20, else [this+0x9B] &= 0xDF.
//
//   uint32_t __thiscall FUN_005dd8c0(void* this, uint32_t flag);   // RET 4 (the only caller, 0x005DBA61: `push eax ; mov ecx,esi ; call`; only the LOW BYTE of the argument is tested: `mov al,[esp+4] ; test al,al`)
//
//   if ((uint8_t)flag != 0) [this+0x9B] |= 0x20 ; else [this+0x9B] &= 0xDF ;
// EAX AT THE RET (R1): only AL is written (`mov al,[esp+4]`), so EAX = (caller's EAX & 0xFFFFFF00) | (flag & 0xFF) on both paths: `entryEax` is the second parameter (the hook stub copies the
// caller's EAX into EDX). Verified in the function lab (tests/lab/FUN_005dd8c0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dd8c0(void* self, uint32_t entryEax, uint32_t flag) {
    const uint8_t al = static_cast<uint8_t>(flag);
    const uint8_t b = h2::rd<uint8_t>(self, 0x9B);
    h2::wr<uint8_t>(self, 0x9B, al != 0 ? static_cast<uint8_t>(b | 0x20u) : static_cast<uint8_t>(b & 0xDFu));
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
