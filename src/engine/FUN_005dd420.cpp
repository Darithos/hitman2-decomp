// FUN_005dd420 -- 0x005DD420 -- set or clear two flag bits of a script value header: with a non-zero (low byte of the) argument [this+7] |= 0x90, else [this+7] &= 0x6F.
//
//   uint32_t __thiscall FUN_005dd420(void* this, uint32_t flag);   // RET 4 (callers 0x005DB9B7 `push 1`, 0x005DB9D3 `push edi`; only the LOW BYTE of the argument is tested: `mov al,[esp+4] ; test al,al`)
//
//   if ((uint8_t)flag != 0) [this+7] |= 0x90 ; else [this+7] &= 0x6F ;
// EAX AT THE RET (R1): only AL is written (`mov al,[esp+4]`), so EAX = (caller's EAX & 0xFFFFFF00) | (flag & 0xFF) on both paths: `entryEax` is the second parameter (the hook stub copies the
// caller's EAX into EDX). Verified in the function lab (tests/lab/FUN_005dd420.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dd420(void* self, uint32_t entryEax, uint32_t flag) {
    const uint8_t al = static_cast<uint8_t>(flag);
    const uint8_t b = h2::rd<uint8_t>(self, 7);
    h2::wr<uint8_t>(self, 7, al != 0 ? static_cast<uint8_t>(b | 0x90u) : static_cast<uint8_t>(b & 0x6Fu));
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
