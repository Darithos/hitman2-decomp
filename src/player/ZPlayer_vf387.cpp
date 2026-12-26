// ZPlayer::vf387 -- 0x0045F5C0 -- stores its stack argument at this+0x9B1 (unaligned dword) and returns it.
//
//   uint32_t __thiscall ZPlayer_vf387(ZPlayer* this, uint32_t value);   // RET 4
//
// EAX at the RET: the argument (mov eax,[esp+4] ; mov [ecx+0x9B1],eax): ALL of EAX is written = value.
// Verified in the function lab (tests/lab/ZPlayer_vf387.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZPlayer_vf387(void* self, void* /*edx*/, uint32_t value) {
    h2::wr<uint32_t>(self, 0x9B1, value);
    return value;
}

} // namespace h2::impl
