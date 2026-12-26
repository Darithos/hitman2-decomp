// ZItemTemplateWeapon vtable slot 194 -- 0x00475610 -- getter: returns the byte at this+0xE0 in AL.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf194_GetCanFireProjectiles(ZItemTemplateWeapon* this, /*caller's EAX on entry*/);   // RET; no stack arguments
//
// Original: `mov al,[ecx+0xE0] ; ret`. Only AL is written: EAX bits 8..31 are the CALLER's EAX on entry, hence `entryEax` (the hook stub
// copies the caller's EAX into EDX). Returns (entryEax & 0xFFFFFF00) | byte. Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf194_GetCanFireProjectiles.cpp, original called
// through lab::EaxThunk, all 32 bits of EAX compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZItemTemplateWeapon_vf194_GetCanFireProjectiles(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | rd<uint8_t>(self, 0xE0);
}

} // namespace h2::impl
