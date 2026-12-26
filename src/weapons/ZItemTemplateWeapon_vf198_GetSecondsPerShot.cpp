// ZItemTemplateWeapon vtable slot 198 -- 0x00475630 -- getter: returns the float at this+0xDC in ST0.
//
//   float __thiscall ZItemTemplateWeapon_vf198_GetSecondsPerShot(ZItemTemplateWeapon* this);   // RET; no stack arguments
//
// Original: `fld dword ptr [ecx+0xDC] ; ret`. The result is left in ST0 (EAX is not written: not an integer result). FLD quiets a signalling NaN.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf198_GetSecondsPerShot.cpp, float bit patterns compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

float __fastcall ZItemTemplateWeapon_vf198_GetSecondsPerShot(void* self, void* /*edx*/) {
    return rd<float>(self, 0xDC);
}

} // namespace h2::impl
