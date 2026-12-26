// FUN_005e6760 -- 0x005E6760 -- flag test on the word at this+0x9A: AL = 1 when (w & 0x2000) == 0 && (w & 0x8000) == 0 && (w & 0x000F) != 0, else 0.
//
//   uint32_t __thiscall FUN_005e6760(void* this);      // plain RET, no stack argument (one caller, 0x005DBF1C: `mov ecx,esi ; call ; test al,al`)
//
//   ax = word [this+0x9A] ;                  // `mov ax,..`: only AX is written
//   ok = !(ah & 0x20) && !(ah & 0x80) && (al & 0x0F) ;
//   return ok ? (EAX with AL = 1) : (EAX with AL = 0)
//
// EAX AT THE RET: bits 16..31 are the CALLER's EAX (`mov ax` writes 16 bits), bits 8..15 = the high byte of the word, AL = the result: EAX = (entryEax & 0xFFFF0000) | (w & 0xFF00) | ok.
// `entryEax` (the hook stub passes the caller's EAX in EDX).
// Verified in the function lab (tests/lab/FUN_005e6760.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e6760(void* self, uint32_t entryEax) {
    const uint32_t w = h2::rd<uint16_t>(self, 0x9A);
    const uint32_t ah = (w >> 8) & 0xFFu;
    const uint32_t al = w & 0xFFu;
    const bool ok = (ah & 0x20u) == 0u && (ah & 0x80u) == 0u && (al & 0x0Fu) != 0u;
    return (entryEax & 0xFFFF0000u) | (w & 0xFF00u) | (ok ? 1u : 0u);
}

} // namespace h2::impl
