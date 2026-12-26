// ZItemTemplateWeapon vtable slot 205 -- 0x00475680 -- getter: returns the dword at this+0xC0.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf205_GetShotsPerMagazine(ZItemTemplateWeapon* this);   // RET; no stack arguments
//
// Original: `mov eax,[ecx+0xC0] ; ret`. EAX = the full dword at this+0xC0 (read unaligned if the offset is odd); nothing is written.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf205_GetShotsPerMagazine.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZItemTemplateWeapon_vf205_GetShotsPerMagazine(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0xC0);
}

} // namespace h2::impl
