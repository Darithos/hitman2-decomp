// ZPlayer::vf343 -- 0x0045C130 -- sets the BYTE at this+0xB0E to 0.
//
//   uint32_t __thiscall ZPlayer_vf343(ZPlayer* this);                // RET (no stack arguments)
//
// EAX at the RET: NEVER WRITTEN, so it is the CALLER's EAX on entry: the second parameter is `entryEax` (the hook stub copies the caller's EAX into EDX) and is returned unchanged.
// Verified in the function lab (tests/lab/ZPlayer_vf343.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZPlayer_vf343(void* self, uint32_t entryEax) {
    h2::wr<uint8_t>(self, 0xB0E, 0);
    return entryEax;
}

} // namespace h2::impl
