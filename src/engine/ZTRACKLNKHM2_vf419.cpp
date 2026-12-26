// ZTRACKLNKHM2::vf419 -- 0x005096F0 -- returns the dword at this+0x752 (unaligned field).
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf419(ZTRACKLNKHM2* this);                // RET (no stack arguments)
//
// EAX at the RET: the loaded dword (mov eax,[ecx+0x752]): ALL of EAX is written.
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf419.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZTRACKLNKHM2_vf419(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x752);
}

} // namespace h2::impl
