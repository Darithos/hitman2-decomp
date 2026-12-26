// ZActor_vf337 -- 0x00465500 -- returns the dword at this+0x574.
//
//   uint32_t __thiscall ZActor_vf337(void* this);   // RET
//
// EAX at the ret: EAX = the full dword.
// Verified in the function lab (tests/lab/ZActor_vf337.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZActor_vf337(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x574);
}

} // namespace h2::impl
