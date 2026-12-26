// ZCONTROL::vf178 -- 0x004BEEC0 -- store the low byte of the stack argument at this+0x88 (a byte store).
//
//   uint32_t __thiscall ZCONTROL_vf178(ZCONTROL* this, uint32_t value);      // RET 4; only AL is defined in EAX (see below)
//
// *(uint8_t*)(this+0x88) = (uint8_t)value;        (bits 8..31 of the argument are ignored; only ONE byte is written)
// EAX at the RET: `mov al,byte ptr [esp+4] ; mov [ecx+0x88],al ; ret 4` -- only AL is written, so EAX = (caller's EAX on entry & 0xFFFFFF00) | (value & 0xFF).
// Second parameter `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/ZCONTROL_vf178.cpp) through lab::EaxThunk, all 32 bits of EAX compared, whole object compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::wr;

uint32_t __fastcall ZCONTROL_vf178(void* self, uint32_t entryEax, uint32_t value) {
    const uint8_t al = static_cast<uint8_t>(value);
    wr<uint8_t>(self, 0x88, al);
    return (entryEax & 0xFFFFFF00u) | static_cast<uint32_t>(al);
}

} // namespace h2::impl
