// ZActor_vf383 -- 0x00463AB0 -- returns the unaligned dword at this+0x682.
//
//   uint32_t __thiscall ZActor_vf383(void* this);   // RET
//
// EAX at the ret: EAX = the full dword.
// Verified in the function lab (tests/lab/ZActor_vf383.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZActor_vf383(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x682);
}

} // namespace h2::impl
