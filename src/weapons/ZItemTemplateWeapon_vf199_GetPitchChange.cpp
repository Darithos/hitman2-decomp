// ZItemTemplateWeapon vtable slot 199 -- 0x00475640 -- getter: returns the dword at this+0xEF.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf199_GetPitchChange(ZItemTemplateWeapon* this);   // RET; no stack arguments
//
// Original: `mov eax,[ecx+0xEF] ; ret`. EAX = the full dword at this+0xEF (read unaligned if the offset is odd); nothing is written.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf199_GetPitchChange.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZItemTemplateWeapon_vf199_GetPitchChange(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0xEF);
}

} // namespace h2::impl
