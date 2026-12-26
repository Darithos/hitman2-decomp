// ZItemTemplateWeapon vtable slot 202 -- 0x00475780 -- getter: returns the float at this+0xCC in ST0.
//
//   float __thiscall ZItemTemplateWeapon_vf202_GetNearRange(ZItemTemplateWeapon* this);   // RET; no stack arguments
//
// Original: `fld dword ptr [ecx+0xCC] ; ret`. The result is left in ST0 (EAX is not written: not an integer result). FLD quiets a signalling NaN.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf202_GetNearRange.cpp, float bit patterns compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

float __fastcall ZItemTemplateWeapon_vf202_GetNearRange(void* self, void* /*edx*/) {
    return rd<float>(self, 0xCC);
}

} // namespace h2::impl
