// ZItemTemplateWeapon vtable slot 223 -- 0x00474F40 -- getter: returns the dword at this+0xAC.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf223_GetSoundHammerBack(ZItemTemplateWeapon* this);   // RET; no stack arguments
//
// Original: `mov eax,[ecx+0xAC] ; ret`. EAX = the full dword at this+0xAC (read unaligned if the offset is odd); nothing is written.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf223_GetSoundHammerBack.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZItemTemplateWeapon_vf223_GetSoundHammerBack(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0xAC);
}

} // namespace h2::impl
