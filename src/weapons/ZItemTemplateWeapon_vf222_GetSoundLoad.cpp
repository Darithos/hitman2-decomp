// ZItemTemplateWeapon vtable slot 222 -- 0x00474F30 -- getter: returns the dword at this+0xA8.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf222_GetSoundLoad(ZItemTemplateWeapon* this);   // RET; no stack arguments
//
// Original: `mov eax,[ecx+0xA8] ; ret`. EAX = the full dword at this+0xA8 (read unaligned if the offset is odd); nothing is written.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf222_GetSoundLoad.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZItemTemplateWeapon_vf222_GetSoundLoad(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0xA8);
}

} // namespace h2::impl
