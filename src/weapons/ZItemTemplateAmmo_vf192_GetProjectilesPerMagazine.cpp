// ZItemTemplateAmmo::vf192_GetProjectilesPerMagazine -- 0x004787C0 -- getter: return the dword at this+0x7C.
//
//   uint32_t __thiscall ZItemTemplateAmmo_vf192_GetProjectilesPerMagazine(ZItemTemplateAmmo* this);                 // plain RET, no stack arguments
//
// EAX AT THE RET: `mov eax,[ecx+0x7C] ; ret`: all of EAX is the loaded dword. Nothing is written.
// Verified in the function lab (tests/lab/ZItemTemplateAmmo_vf192_GetProjectilesPerMagazine.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplateAmmo_vf192_GetProjectilesPerMagazine(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x7C);
}

} // namespace h2::impl
