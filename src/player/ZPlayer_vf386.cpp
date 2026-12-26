// ZPlayer::vf386 -- 0x0045F5D0 -- returns the dword at this + index*4 + 0x9B9 (unaligned; the address is computed modulo 2^32 like the original's scaled operand).
//
//   uint32_t __thiscall ZPlayer_vf386(ZPlayer* this, uint32_t index);   // RET 4
//
// EAX at the RET: the loaded dword (mov eax,[esp+4] ; mov eax,[ecx+eax*4+0x9B9]): ALL of EAX is written.
// Verified in the function lab (tests/lab/ZPlayer_vf386.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZPlayer_vf386(void* self, void* /*edx*/, uint32_t index) {
    const uintptr_t addr = reinterpret_cast<uintptr_t>(self) + static_cast<uintptr_t>(index * 4u + 0x9B9u);   // 32-bit wrap-around as in hardware
    return h2::rd<uint32_t>(reinterpret_cast<const void*>(addr), 0);
}

} // namespace h2::impl
