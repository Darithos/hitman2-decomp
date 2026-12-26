// ZItemTemplateWeapon::vf215_GetSoundShot -- 0x00474EC0 -- getter: return the dword at this+0x8C.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf215_GetSoundShot(ZItemTemplateWeapon* this);                 // plain RET, no stack arguments
//
// EAX AT THE RET: `mov eax,[ecx+0x8C] ; ret`: all of EAX is the loaded dword. Nothing is written.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf215_GetSoundShot.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplateWeapon_vf215_GetSoundShot(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x8C);
}

} // namespace h2::impl
