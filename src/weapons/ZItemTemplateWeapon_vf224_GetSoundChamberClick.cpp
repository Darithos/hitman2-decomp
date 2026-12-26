// ZItemTemplateWeapon vtable slot 224 -- 0x00474F50 -- getter: returns the dword at this+0xB0.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf224_GetSoundChamberClick(ZItemTemplateWeapon* this);   // RET; no stack arguments
//
// Original: `mov eax,[ecx+0xB0] ; ret`. EAX = the full dword at this+0xB0 (read unaligned if the offset is odd); nothing is written.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf224_GetSoundChamberClick.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZItemTemplateWeapon_vf224_GetSoundChamberClick(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0xB0);
}

} // namespace h2::impl
