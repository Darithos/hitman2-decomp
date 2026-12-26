// FUN_0046fe20 -- 0x0046FE20 -- exchange a flag byte: return the old byte at this+0 in AL and store the new value's low byte there.
//
//   uint32_t __thiscall FUN_0046fe20(void* this, uint32_t value);     // RET 4; only AL is written (`mov al,[ecx]`), EAX bits 8..31 = the caller's EAX
//
//   dl = (uint8)value ; al = [this] ; [this] = dl ; return (entryEax & 0xFFFFFF00) | al
//
// Only the LOW BYTE of the stack argument is read (`mov dl,[esp+4]`); EDX's other bits are not used. EAX AT THE RET: bits 8..31 are the caller's, so `entryEax` (the hook stub passes the
// caller's EAX in EDX). Convention from the asm (ECX read, one stack argument, RET 4) and the caller 0x00484587 (`push 1 ; mov ecx,edi ; call`, EAX unused).
// Verified in the function lab (tests/lab/FUN_0046fe20.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0046fe20(void* self, uint32_t entryEax, uint32_t value) {
    const uint8_t al = h2::rd<uint8_t>(self, 0);
    h2::wr<uint8_t>(self, 0, static_cast<uint8_t>(value));
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
