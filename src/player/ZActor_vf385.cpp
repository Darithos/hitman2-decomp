// ZActor_vf385 -- 0x00463AC0 -- returns the unaligned dword at this+0x53F.
//
//   uint32_t __thiscall ZActor_vf385(void* this);   // RET
//
// EAX at the ret: EAX = the full dword.
// Verified in the function lab (tests/lab/ZActor_vf385.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZActor_vf385(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x53F);
}

} // namespace h2::impl
