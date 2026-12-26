// ZSlider::vf206 -- 0x004C2F80 -- set the range [lo, hi] (this+0xA4 / 0xA8), then vf207(hi - lo + 1) and vf211(0).
//
//   uint32_t __thiscall ZSlider_vf206(ZSlider* this, int32_t lo, int32_t hi);                          // RET 8; RETURNS the result of the vf211 call (callers use it)
//
// this->0xA8 = hi;  this->0xA4 = lo;  this.vf207(hi - lo + 1);  return this.vf211(0);                     // 32-bit wrap-around arithmetic; EAX = the vf211 result (the vf207 result is dropped)
// Verified in the function lab (tests/lab/ZSlider_vf206.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSlider_vf206(void* self, void* /*edx*/, int32_t lo, int32_t hi) {
    wr<int32_t>(self, 0xA8, hi);
    wr<int32_t>(self, 0xA4, lo);
    h2::vcall<void>(self, 207, static_cast<uint32_t>(hi) - static_cast<uint32_t>(lo) + 1u);
    return h2::vcall<uint32_t>(self, 211, 0u);
}

} // namespace h2::impl
