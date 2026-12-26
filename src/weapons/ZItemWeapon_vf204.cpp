// ZItemWeapon vtable slot 204 -- 0x00475C20 -- getter: returns the byte at this+0xEE in AL.
//
//   uint32_t __thiscall ZItemWeapon_vf204(ZItemWeapon* this, /*caller's EAX on entry*/);   // RET; no stack arguments
//
// Original: `mov al,[ecx+0xEE] ; ret`. Only AL is written: EAX bits 8..31 are the CALLER's EAX on entry, hence `entryEax` (the hook stub
// copies the caller's EAX into EDX). Returns (entryEax & 0xFFFFFF00) | byte. Verified in the function lab (tests/lab/ZItemWeapon_vf204.cpp, original called
// through lab::EaxThunk, all 32 bits of EAX compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZItemWeapon_vf204(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | rd<uint8_t>(self, 0xEE);
}

} // namespace h2::impl
