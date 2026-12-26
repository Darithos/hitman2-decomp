// ZItemTemplateWeapon vtable slot 219 -- 0x00474F00 -- getter: returns the dword at this+0x9C.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf219_GetSoundClipOut(ZItemTemplateWeapon* this);   // RET; no stack arguments
//
// Original: `mov eax,[ecx+0x9C] ; ret`. EAX = the full dword at this+0x9C (read unaligned if the offset is odd); nothing is written.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf219_GetSoundClipOut.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZItemTemplateWeapon_vf219_GetSoundClipOut(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x9C);
}

} // namespace h2::impl
