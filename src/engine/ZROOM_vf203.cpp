// ZROOM::vf203 -- 0x0044F0B0 -- returns the dword at this+0x8B (unaligned field).
//
//   uint32_t __thiscall ZROOM_vf203(ZROOM* this);                // RET (no stack arguments)
//
// EAX at the RET: the loaded dword (mov eax,[ecx+0x8B]): ALL of EAX is written.
// Verified in the function lab (tests/lab/ZROOM_vf203.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZROOM_vf203(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x8B);
}

} // namespace h2::impl
