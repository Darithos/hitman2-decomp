// ZItemWeapon vtable slot 212 -- 0x00475C30 -- setter: stores the low byte of a stack argument at this+0xF4.
//
//   uint32_t __thiscall ZItemWeapon_vf212(ZItemWeapon* this, uint32_t value /*only the low byte is read*/);   // RET 4; caller's EAX on entry -> `entryEax`
//
// Original: `mov al,[esp+4] ; mov [ecx+0xF4],al ; ret 4`. Only AL is written: EAX bits 8..31 are the CALLER's EAX on entry, hence `entryEax`;
// returns (entryEax & 0xFFFFFF00) | (value & 0xFF). Verified in the function lab (tests/lab/ZItemWeapon_vf212.cpp, original called through lab::EaxThunk,
// all 32 bits of EAX compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZItemWeapon_vf212(void* self, uint32_t entryEax, uint32_t value) {
    const uint8_t b = static_cast<uint8_t>(value);
    wr<uint8_t>(self, 0xF4, b);
    return (entryEax & 0xFFFFFF00u) | b;
}

} // namespace h2::impl
