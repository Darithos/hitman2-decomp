// ZScrollbar::vf211 -- 0x004C00F0 -- clamp a float into [K1, K2], store (float)(this->0xC0 * clamped) at this->0xBC, then vf205().
//
//   uint32_t __thiscall ZScrollbar_vf211(ZScrollbar* this, uint32_t xBits);                            // RET 4; RETURNS the result of the vf205 call (callers use it)
//                                                                                                       // (the float argument is taken as raw bits)
//
// K1 / K2 = the floats at 0x0063B7F0 / 0x0063B7E8.  v = x < K1 ? K1 : x > K2 ? K2 : x;                  // a NaN passes through
// this->0xBC = (float)((double)(int32_t)this->0xC0 * v);  return this.vf205();                           // EAX = the vf205 result, passed straight through
// (x87 arithmetic in double, rounded to float on the store.) Verified in the function lab (tests/lab/ZScrollbar_vf211.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZScrollbar_vf211(void* self, void* /*edx*/, uint32_t xBits) {
    float x;
    memcpy(&x, &xBits, 4);
    const float lo = rd<float>(reinterpret_cast<const void*>(static_cast<uintptr_t>(0x0063B7F0u)), 0);
    const float hi = rd<float>(reinterpret_cast<const void*>(static_cast<uintptr_t>(0x0063B7E8u)), 0);
    double v = x;
    if (x < lo) v = lo;
    else if (x > hi) v = hi;
    const double n = static_cast<double>(rd<int32_t>(self, 0xC0));
    wr<float>(self, 0xBC, static_cast<float>(n * v));
    return h2::vcall<uint32_t>(self, 205);
}

} // namespace h2::impl
