// ZActor_vf353 -- 0x00465670 -- returns the unaligned dword at this+0x513 (getter of vf352).
//
//   uint32_t __thiscall ZActor_vf353(void* this);   // RET
//
// EAX at the ret: EAX = the full dword.
// Verified in the function lab (tests/lab/ZActor_vf353.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZActor_vf353(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x513);
}

} // namespace h2::impl
