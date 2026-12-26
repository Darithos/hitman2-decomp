// ZConditionList vtable slot 167 -- 0x0046CA80 -- piecewise "ramp" function of four floats (a pure function; `this` is not used).
//
//   float __thiscall ZConditionList_vf167(ZConditionList* this, float a1, float a2, float a3, float a4);   // RET 0x10, result in ST0
//
//   a1 <  a2 : 0.0                                  (the float at 0x0063B7F0)
//   a1 >  a4 : (a4 / a1) * 0.05                     (the float at 0x006412E4)
//   a1 <  a3 : (a1 - a2) / (a3 - a2)
//   else     : (a4 - a1) / ((a4 - a3) * 0.5) + 0.1  (floats at 0x0063B864 and 0x0063F4BC)
//
// Every comparison is an ordered one (a NaN falls through to the next case). x87 extended precision, no rounding between steps. The arguments are
// passed as raw bits here only so that a signalling NaN is not altered on the way in. Verified in the function lab (tests/lab/ZConditionList_vf167.cpp).
// Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

float __fastcall ZConditionList_vf167(void* /*self*/, void* /*edx*/, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    float a1, a2, a3, a4;
    std::memcpy(&a1, &b1, 4);
    std::memcpy(&a2, &b2, 4);
    std::memcpy(&a3, &b3, 4);
    std::memcpy(&a4, &b4, 4);
    if (a1 < a2) return 0.0f;
    if (a1 > a4) return static_cast<float>((static_cast<double>(a4) / a1) * 0.05f);
    if (a1 < a3) return static_cast<float>((static_cast<double>(a1) - a2) / (static_cast<double>(a3) - a2));
    return static_cast<float>((static_cast<double>(a4) - a1) / ((static_cast<double>(a4) - a3) * 0.5) + 0.1f);
}

} // namespace h2::impl
