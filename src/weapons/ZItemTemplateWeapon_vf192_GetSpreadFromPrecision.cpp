// ZItemTemplateWeapon vtable slot 192 -- 0x00475690 -- GetSpreadFromPrecision: float at +0xC8 is the weapon's precision.
// 
//   float __thiscall ZItemTemplateWeapon_vf192_GetSpreadFromPrecision(ZItemTemplateWeapon* this);   // RET, result in ST0
// 
// x = precision - 1.0;  x is clamped to [0.0, 10.0] (a NaN passes through);  result = x * 0.1.
// The constants live in .rdata: 1.0 @0x63B7E8, 0.0 @0x63B7F0, 10.0 @0x63FEE4, 0.1f @0x63F4BC.
//
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf192_GetSpreadFromPrecision.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

float __fastcall ZItemTemplateWeapon_vf192_GetSpreadFromPrecision(void* self, void* /*edx*/) {
    float x = rd<float>(self, 0xC8) - 1.0f;
    if (x < 0.0f) return 0.0f * 0.1f;        // below the range: the lower clamp (0.0) times the scale
    if (x > 10.0f) x = 10.0f;
    return x * 0.1f;
}

} // namespace h2::impl
