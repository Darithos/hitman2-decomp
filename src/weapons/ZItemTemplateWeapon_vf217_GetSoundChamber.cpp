// ZItemTemplateWeapon::vf217_GetSoundChamber -- 0x00474EE0 -- getter: return the dword at this+0x94.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf217_GetSoundChamber(ZItemTemplateWeapon* this);                 // plain RET, no stack arguments
//
// EAX AT THE RET: `mov eax,[ecx+0x94] ; ret`: all of EAX is the loaded dword. Nothing is written.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf217_GetSoundChamber.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplateWeapon_vf217_GetSoundChamber(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x94);
}

} // namespace h2::impl
