// ZGEOM vtable slot 95 -- 0x0043CF70 -- box distance of a point: the largest of |p - c| - h over the three axes.
//
//   float __thiscall ZGEOM_vf095(ZGEOM* this, const float point[3]);         // RET 4, result in ST0
//
// box = this->+0x08; centre c = box->+0x30..+0x38, half extents h = box->+0x40..+0x48 (floats). d = (float)(p - c) per axis (rounded to float),
// e_x = |d_x| - h_x kept at x87 precision, e_y and e_z rounded to float. Result: e_x > e_y ? (e_x > e_z ? e_x : e_z) : (e_y > e_z ? e_y : e_z).
// Every comparison is "ordered and greater" (a NaN falls to the else side), as in the original.
//
// Verified in the function lab (tests/lab/ZGEOM_vf095.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

static float zgeom095_abs(float f) {                       // clears the sign bit, exactly like AND 0x7FFFFFFF
    uint32_t u;
    std::memcpy(&u, &f, sizeof u);
    u &= 0x7FFFFFFFu;
    std::memcpy(&f, &u, sizeof f);
    return f;
}

float __fastcall ZGEOM_vf095(void* self, void* /*edx*/, const void* point) {
    const void* c = static_cast<const uint8_t*>(rdp(self, 0x08)) + 0x30;
    const float dx = static_cast<float>(static_cast<double>(rd<float>(point, 0x0)) - rd<float>(c, 0x0));
    const float dy = static_cast<float>(static_cast<double>(rd<float>(point, 0x4)) - rd<float>(c, 0x4));
    const float dz = static_cast<float>(static_cast<double>(rd<float>(point, 0x8)) - rd<float>(c, 0x8));
    const void* box = rdp(self, 0x08);                      // the original reads this->+0x08 a second time here
    const double ex = static_cast<double>(zgeom095_abs(dx)) - rd<float>(box, 0x40);
    const float ey = static_cast<float>(static_cast<double>(zgeom095_abs(dy)) - rd<float>(box, 0x44));
    const float ez = static_cast<float>(static_cast<double>(zgeom095_abs(dz)) - rd<float>(box, 0x48));
    if (ex > ey) return (ex > ez) ? static_cast<float>(ex) : ez;
    return (ey > ez) ? ey : ez;
}

} // namespace h2::impl
