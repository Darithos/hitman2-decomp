// ZPlayer::vf375 -- 0x0045B890 -- returns the BYTE at this+0xB10 in AL.
//
//   uint32_t __thiscall ZPlayer_vf375(ZPlayer* this);                // RET (no stack arguments)
//
// EAX at the RET: only AL is written (mov al,[ecx+0xB10]), so EAX bits 8..31 are the CALLER's EAX on entry: the second parameter is `entryEax` (the hook stub copies the
// caller's EAX into EDX) and the result is (entryEax & 0xFFFFFF00) | byte.
// Verified in the function lab (tests/lab/ZPlayer_vf375.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZPlayer_vf375(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | h2::rd<uint8_t>(self, 0xB10);
}

} // namespace h2::impl
