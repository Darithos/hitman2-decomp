// ZBOXGATEGROUP vtable slot 170 -- 0x0042F6F0 -- classify a point against the box [lo, hi] stored at this+0x5C.. (a 6-bit outcode).
//
//   uint32_t __thiscall ZBOXGATEGROUP_vf170(ZBOXGATEGROUP* this, const float point[3]);   // RET 4
//
// lo = floats at +0x5C (x), +0x60 (y), +0x64 (z); hi = floats at +0x68 (x), +0x6C (y), +0x70 (z). Per axis: bit "low" (x: 0x1, y: 0x4, z: 0x10) when
// p <= lo, otherwise bit "high" (x: 0x2, y: 0x8, z: 0x20) when p >= hi; a NaN component (or NaN bound) yields neither. EAX = the OR of the three.
// Verified in the function lab (tests/lab/ZBOXGATEGROUP_vf170.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBOXGATEGROUP_vf170(void* self, void* /*edx*/, const void* point) {
    uint32_t r = 0;
    const float x = rd<float>(point, 0x0);
    if (x <= rd<float>(self, 0x5C)) r = 0x1;
    else if (x >= rd<float>(self, 0x68)) r = 0x2;
    const float y = rd<float>(point, 0x4);
    if (y <= rd<float>(self, 0x60)) r |= 0x4;
    else if (y >= rd<float>(self, 0x6C)) r |= 0x8;
    const float z = rd<float>(point, 0x8);
    if (z <= rd<float>(self, 0x64)) r |= 0x10;
    else if (z >= rd<float>(self, 0x70)) r |= 0x20;
    return r;
}

} // namespace h2::impl
