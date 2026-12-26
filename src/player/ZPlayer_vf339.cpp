// ZPlayer::vf339 -- 0x0045C110 -- stores the low BYTE of its stack argument at this+0xB11 (the argument is a dword on the stack, only AL is read).
//
//   uint32_t __thiscall ZPlayer_vf339(ZPlayer* this, uint32_t value);   // RET 4
//
// EAX at the RET: only AL is written (mov al,[esp+4]), so EAX bits 8..31 are the CALLER's EAX on entry: the second parameter is `entryEax` (the hook stub copies the
// caller's EAX into EDX) and the result is (entryEax & 0xFFFFFF00) | (value & 0xFF).
// Verified in the function lab (tests/lab/ZPlayer_vf339.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZPlayer_vf339(void* self, uint32_t entryEax, uint32_t value) {
    const uint8_t b = static_cast<uint8_t>(value);
    h2::wr<uint8_t>(self, 0xB11, b);
    return (entryEax & 0xFFFFFF00u) | b;
}

} // namespace h2::impl
