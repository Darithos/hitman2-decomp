// ZGEOM_vf015 -- 0x004547D0 -- returns the constant 0xFFFFFFFFu (EAX written in full).
//
//   uint32_t __thiscall ZGEOM_vf015(void* this);   // RET
//
// EAX at return: EAX = 0xFFFFFFFFu in full (the original writes all of EAX).
// Verified in the function lab (tests/lab/ZGEOM_vf015.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZGEOM_vf015(void* /*self*/, void* /*edx*/) {
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
