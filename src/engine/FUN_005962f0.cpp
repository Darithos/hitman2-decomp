// FUN_005962f0 -- 0x005962F0 -- (vehicle.cpp) byte setter: store the low byte of the argument at this+0x1A7.
//
//   uint32_t __thiscall FUN_005962f0(void* this, uint32_t value);    // RET 4; EAX = (caller's EAX & 0xFFFFFF00) | (value & 0xFF)
//
//   al = byte [esp+4];  byte [this+0x1A7] = al;  ret 4
//
// EAX AT THE RET: only AL is written (`mov al,[esp+4]`), bits 8..31 are the CALLER's: second parameter `entryEax` (the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/FUN_005962f0.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005962f0(void* self, uint32_t entryEax, uint32_t value) {
    const uint8_t b = static_cast<uint8_t>(value);
    h2::wr<uint8_t>(self, 0x1A7, b);
    return (entryEax & 0xFFFFFF00u) | b;
}

} // namespace h2::impl
