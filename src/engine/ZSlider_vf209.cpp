// ZSlider::vf209 -- 0x004C3600 -- when lo <= value <= hi (signed, lo = this+0xA4, hi = this+0xA8): store (value-lo)/(hi-lo) as a float at this+0xB4 and run vf211(extra).
//
//   bool __thiscall ZSlider_vf209(ZSlider* this, int32_t value, uint32_t extra);                       // RET 8; bool in AL
//
// if (value < lo || value > hi) return false;
// this->0xB4 = (float)((double)(value - lo) / (double)(hi - lo));  this.vf211(extra);  return true;       // hi == lo gives 0/0 (a NaN)
// Verified in the function lab (tests/lab/ZSlider_vf209.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZSlider_vf209(void* self, void* /*edx*/, int32_t value, uint32_t extra) {
    const int32_t lo = rd<int32_t>(self, 0xA4);
    if (value < lo) return false;
    const int32_t hi = rd<int32_t>(self, 0xA8);
    if (value > hi) return false;
    const int32_t num = static_cast<int32_t>(static_cast<uint32_t>(value) - static_cast<uint32_t>(lo));
    const int32_t den = static_cast<int32_t>(static_cast<uint32_t>(hi) - static_cast<uint32_t>(lo));
    wr<float>(self, 0xB4, static_cast<float>(static_cast<double>(num) / static_cast<double>(den)));
    h2::vcall<void>(self, 211, extra);
    return true;
}

} // namespace h2::impl
