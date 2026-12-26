// ZTRACKLNKHM2::vf390 -- 0x0050AA90 -- returns the dword at this+0x75A (unaligned field).
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf390(ZTRACKLNKHM2* this);                // RET (no stack arguments)
//
// EAX at the RET: the loaded dword (mov eax,[ecx+0x75A]): ALL of EAX is written.
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf390.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZTRACKLNKHM2_vf390(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x75A);
}

} // namespace h2::impl
