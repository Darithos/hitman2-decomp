// ZItemTemplateWeapon vtable slot 221 -- 0x00474F20 -- getter: returns the dword at this+0xA4.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf221_GetSoundClose(ZItemTemplateWeapon* this);   // RET; no stack arguments
//
// Original: `mov eax,[ecx+0xA4] ; ret`. EAX = the full dword at this+0xA4 (read unaligned if the offset is odd); nothing is written.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf221_GetSoundClose.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZItemTemplateWeapon_vf221_GetSoundClose(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0xA4);
}

} // namespace h2::impl
