// FUN_005f4430 -- 0x005F4430 -- setter: store the low byte of the argument at this+0xA273 (the byte FUN_005f43f0 reads).
//
//   uint32_t __thiscall FUN_005f4430(void* this, uint32_t a1);      // RET 4; only AL is written (`mov al,[esp+4]`)
//
//   [this+0xA273] = (uint8_t)a1 ; return (entryEax & 0xFFFFFF00) | (uint8_t)a1 ;
// EAX AT THE RET: `mov al,byte ptr [esp+4]` writes only AL, so EAX = (the caller's EAX & 0xFFFFFF00) | al: `entryEax` (the hook stub passes the caller's EAX in EDX). The other three bytes
// of the argument are ignored (a byte load and a byte store).
// No direct caller: referenced only from the vtable cell 0x00661F20 (vtable slot, thiscall by convention: ECX is read before it is written, RET 4 = one argument).
// Verified in the function lab (tests/lab/FUN_005f4430.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f4430(void* self, uint32_t entryEax, uint32_t a1) {
    const uint8_t al = static_cast<uint8_t>(a1);
    h2::wr<uint8_t>(self, 0xA273, al);
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
