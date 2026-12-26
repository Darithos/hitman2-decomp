// ZMoveOnSpline vtable slot 194 -- 0x005933D0 -- store two dwords at +0x187 and +0x18B.
//
//   uint32_t __thiscall ZMoveOnSpline_vf194(ZMoveOnSpline* this, uint32_t a, uint32_t b);   // RET 8; RETURNS a (the first stack argument, left in EAX; callers use it)
//
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf194.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMoveOnSpline_vf194(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    wr<uint32_t>(self, 0x187, a);
    wr<uint32_t>(self, 0x18B, b);
    return a;
}

} // namespace h2::impl
