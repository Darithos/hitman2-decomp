// ZItemTemplateWeapon vtable slot 218 -- 0x00474EF0 -- getter: returns the dword at this+0x98.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf218_GetSoundClipIn(ZItemTemplateWeapon* this);   // RET; no stack arguments
//
// Original: `mov eax,[ecx+0x98] ; ret`. EAX = the full dword at this+0x98 (read unaligned if the offset is odd); nothing is written.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf218_GetSoundClipIn.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZItemTemplateWeapon_vf218_GetSoundClipIn(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x98);
}

} // namespace h2::impl
