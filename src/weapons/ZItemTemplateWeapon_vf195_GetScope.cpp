// ZItemTemplateWeapon vtable slot 195 -- 0x00475600 -- getter: returns the byte at this+0xE2 in AL.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf195_GetScope(ZItemTemplateWeapon* this, /*caller's EAX on entry*/);   // RET; no stack arguments
//
// Original: `mov al,[ecx+0xE2] ; ret`. Only AL is written: EAX bits 8..31 are the CALLER's EAX on entry, hence `entryEax` (the hook stub
// copies the caller's EAX into EDX). Returns (entryEax & 0xFFFFFF00) | byte. Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf195_GetScope.cpp, original called
// through lab::EaxThunk, all 32 bits of EAX compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZItemTemplateWeapon_vf195_GetScope(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | rd<uint8_t>(self, 0xE2);
}

} // namespace h2::impl
