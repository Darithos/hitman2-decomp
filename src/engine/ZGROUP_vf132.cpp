// ZGROUP_vf132 -- 0x0040F270 -- returns the constant 0u (EAX written in full).
//
//   uint32_t __thiscall ZGROUP_vf132(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10
//
// EAX at return: EAX = 0u in full (the original writes all of EAX).
// The 4 stack arguments popped by the RET, never read.
// Verified in the function lab (tests/lab/ZGROUP_vf132.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZGROUP_vf132(void* /*self*/, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/) {
    return 0u;
}

} // namespace h2::impl
