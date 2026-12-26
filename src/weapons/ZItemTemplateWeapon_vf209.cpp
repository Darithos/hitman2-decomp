// ZItemTemplateWeapon::vf209 -- 0x00474E90 -- getter: return the dword at this+0xE3.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf209(ZItemTemplateWeapon* this);                 // plain RET, no stack arguments
//
// EAX AT THE RET: `mov eax,[ecx+0xE3] ; ret`: all of EAX is the loaded dword.  The dword is UNALIGNED (odd offset). Nothing is written.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf209.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplateWeapon_vf209(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0xE3);
}

} // namespace h2::impl
