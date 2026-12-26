// ZHM2ItemTemplateWeapon_vf171 -- 0x00503E30 -- returns the constant 0x0068D928u (EAX written in full).
//
//   uint32_t __thiscall ZHM2ItemTemplateWeapon_vf171(void* this);   // RET
//
// EAX at return: EAX = 0x0068D928u in full (the original writes all of EAX).
// Verified in the function lab (tests/lab/ZHM2ItemTemplateWeapon_vf171.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZHM2ItemTemplateWeapon_vf171(void* /*self*/, void* /*edx*/) {
    return 0x0068D928u;
}

} // namespace h2::impl
