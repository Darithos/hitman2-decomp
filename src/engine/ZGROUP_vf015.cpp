// ZGROUP_vf015 -- 0x00440DD0 -- returns the constant 3u (EAX written in full).
//
//   uint32_t __thiscall ZGROUP_vf015(void* this);   // RET
//
// EAX at return: EAX = 3u in full (the original writes all of EAX).
// Verified in the function lab (tests/lab/ZGROUP_vf015.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZGROUP_vf015(void* /*self*/, void* /*edx*/) {
    return 3u;
}

} // namespace h2::impl
