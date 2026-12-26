// ZActor_vf379 -- 0x00463AA0 -- returns the unaligned dword at this+0x67E.
//
//   uint32_t __thiscall ZActor_vf379(void* this);   // RET
//
// EAX at the ret: EAX = the full dword.
// Verified in the function lab (tests/lab/ZActor_vf379.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZActor_vf379(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x67E);
}

} // namespace h2::impl
