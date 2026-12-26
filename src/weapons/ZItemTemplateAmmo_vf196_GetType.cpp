// ZItemTemplateAmmo vtable slot 196 -- 0x004787D0 -- getter: the ammo type, the dword at +0x8C.
//
//   uint32_t __thiscall ZItemTemplateAmmo_vf196_GetType(ZItemTemplateAmmo* this);      // plain RET; RETURNS EAX = [this+0x8C] (`mov eax,[ecx+0x8c]`)
//
// Verified in the function lab (tests/lab/ZItemTemplateAmmo_vf196_GetType.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplateAmmo_vf196_GetType(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x8C);
}

} // namespace h2::impl
