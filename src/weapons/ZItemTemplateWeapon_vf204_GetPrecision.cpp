// ZItemTemplateWeapon vtable slot 204 -- 0x004759C0 -- getter: returns the float at this+0xC8 in ST0.
//
//   float __thiscall ZItemTemplateWeapon_vf204_GetPrecision(ZItemTemplateWeapon* this);   // RET; no stack arguments
//
// Original: `fld dword ptr [ecx+0xC8] ; ret`. The result is left in ST0 (EAX is not written: not an integer result). FLD quiets a signalling NaN.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf204_GetPrecision.cpp, float bit patterns compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

float __fastcall ZItemTemplateWeapon_vf204_GetPrecision(void* self, void* /*edx*/) {
    return rd<float>(self, 0xC8);
}

} // namespace h2::impl
