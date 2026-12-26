// ZBoxPrimitive vtable slot 91 -- 0x0044BCF0 -- is the point inside the box shrunk by a radius: |p[i]| <= half[i] - radius on all three axes.
//
//   bool __thiscall ZBoxPrimitive_vf091(ZBoxPrimitive* this, const float point[3], float radius);   // RET 8, bool in AL
//
// half = floats at this->+0x18, +0x1C, +0x20. Per axis d = half - radius (kept at x87 precision, not rounded), a = |p| (sign bit cleared); the
// axis fails when d < a or when either value is NaN. The axes are tested in order and the first failure returns false.
// Verified in the function lab (tests/lab/ZBoxPrimitive_vf091.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

static float zbox091_abs(uint32_t bits) {                       // clears the sign bit, exactly like AND 0x7FFFFFFF
    bits &= 0x7FFFFFFFu;
    float f;
    std::memcpy(&f, &bits, sizeof f);
    return f;
}

bool __fastcall ZBoxPrimitive_vf091(void* self, void* /*edx*/, const void* point, uint32_t radiusBits) {
    float radius;
    std::memcpy(&radius, &radiusBits, sizeof radius);
    for (uintptr_t axis = 0; axis < 3; ++axis) {
        const double d = static_cast<double>(rd<float>(self, 0x18 + axis * 4)) - radius;
        const double a = zbox091_abs(rd<uint32_t>(point, axis * 4));
        if (!(d >= a)) return false;
    }
    return true;
}

} // namespace h2::impl
