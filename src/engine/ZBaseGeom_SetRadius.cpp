// ZBaseGeom::SetRadius -- 0x005BBCC0 -- set the radius (a raw float bit pattern) and mark the geom's bounds dirty.
//
//   uint32_t __thiscall ZBaseGeom::SetRadius(ZBaseGeom* this, uint32_t radius);   // RET 4; EAX = radius (`mov eax,[esp+4]`, all of EAX)
//
//   this[0x4C] = radius;  this[0x3C] |= 0x100000;  return radius;
//
// Verified as a thiscall in the callers (0x00438B79: `fstp [esp]; call` with ECX = geom). Verified in the function lab (tests/lab/ZBaseGeom_SetRadius.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZBaseGeom_SetRadius(void* self, void* /*edx*/, uint32_t radius) {
    h2::wr<uint32_t>(self, 0x4C, radius);
    h2::wr<uint32_t>(self, 0x3C, h2::rd<uint32_t>(self, 0x3C) | 0x00100000u);
    return radius;
}

} // namespace h2::impl
