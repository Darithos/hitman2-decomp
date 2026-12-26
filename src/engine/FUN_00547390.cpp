// FUN_00547390 -- 0x00547390 -- (invdetails.cpp, CInvDetails) store a flag byte: this->0x59 = (uint8_t)a1. Callers: RefreshItemView 0x0054A246 (`push 1`) and 0x0054A259 (`push 0`).
//
//   uint32_t __thiscall FUN_00547390(void* this, uint32_t a1);   // RET 4; only the low byte of a1 is read (`mov al,[esp+4]`)
//
//   this->0x59 = (uint8_t)a1;
//   return (entryEax & 0xFFFFFF00) | (uint8_t)a1;                 // `mov al,[esp+4]` writes only AL: EAX bits 8..31 are the CALLER's EAX (entryEax)
//
// The hook stub copies the caller's EAX into EDX for the parameter named entryEax.
// Verified in the function lab (tests/lab/FUN_00547390.cpp), original entered through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00547390(void* self, uint32_t entryEax, uint32_t a1) {
    const uint8_t b = static_cast<uint8_t>(a1);
    h2::wr<uint8_t>(self, 0x59, b);
    return (entryEax & 0xFFFFFF00u) | b;
}

} // namespace h2::impl
