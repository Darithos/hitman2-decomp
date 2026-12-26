// ZTRACKLNKHM2::vf418 -- 0x005096E0 -- returns the dword at this+0x746 (unaligned field).
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf418(ZTRACKLNKHM2* this);                // RET (no stack arguments)
//
// EAX at the RET: the loaded dword (mov eax,[ecx+0x746]): ALL of EAX is written.
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf418.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZTRACKLNKHM2_vf418(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x746);
}

} // namespace h2::impl
