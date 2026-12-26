// ZGEOM_vf124 -- 0x00481C90 -- returns the constant 0u (EAX written in full).
//
//   uint32_t __thiscall ZGEOM_vf124(void* this, uint32_t a1);   // RET 0x4
//
// EAX at return: EAX = 0u in full (the original writes all of EAX).
// The 1 stack argument popped by the RET, never read.
// Verified in the function lab (tests/lab/ZGEOM_vf124.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZGEOM_vf124(void* /*self*/, void* /*edx*/, uint32_t /*a1*/) {
    return 0u;
}

} // namespace h2::impl
