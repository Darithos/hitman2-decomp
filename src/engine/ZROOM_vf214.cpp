// ZROOM::vf214 -- 0x0044F100 -- returns the dword at this+0x9F (unaligned field).
//
//   uint32_t __thiscall ZROOM_vf214(ZROOM* this);                // RET (no stack arguments)
//
// EAX at the RET: the loaded dword (mov eax,[ecx+0x9F]): ALL of EAX is written.
// Verified in the function lab (tests/lab/ZROOM_vf214.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZROOM_vf214(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x9F);
}

} // namespace h2::impl
