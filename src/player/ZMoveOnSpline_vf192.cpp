// ZMoveOnSpline::vf192 -- 0x00593370 -- hand the value stored at this+0x17B (unaligned) to vf177 and clear it.
//
//   uint32_t __thiscall ZMoveOnSpline_vf192(ZMoveOnSpline* this);                                    // RET; RETURNS 0 when the field is 0, else the EAX of vf177 (callers use it)
//
// if (this->0x17B) { r = this.vf177(this->0x17B);  this->0x17B = 0;  return r; }  return 0;           // EAX = the field (0) on the early path, vf177's EAX otherwise
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf192.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMoveOnSpline_vf192(void* self, void* /*edx*/) {
    const uint32_t v = rd<uint32_t>(self, 0x17B);
    if (v == 0) return v;                                       // EAX still holds the (zero) field
    const uint32_t r = h2::vcall<uint32_t>(self, 177, v);
    wr<uint32_t>(self, 0x17B, 0);
    return r;
}

} // namespace h2::impl
