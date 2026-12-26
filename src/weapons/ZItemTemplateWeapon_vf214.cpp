// ZItemTemplateWeapon::vf214 -- 0x00474EB0 -- getter: return the dword at this+0x88.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf214(ZItemTemplateWeapon* this);                 // plain RET, no stack arguments
//
// EAX AT THE RET: `mov eax,[ecx+0x88] ; ret`: all of EAX is the loaded dword. Nothing is written.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf214.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplateWeapon_vf214(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x88);
}

} // namespace h2::impl
