// ZItemTemplateAmmo::vf193_GetProjPerShot -- 0x004785D0 -- getter: return the dword at this+0x80.
//
//   uint32_t __thiscall ZItemTemplateAmmo_vf193_GetProjPerShot(ZItemTemplateAmmo* this);                 // plain RET, no stack arguments
//
// EAX AT THE RET: `mov eax,[ecx+0x80] ; ret`: all of EAX is the loaded dword. Nothing is written.
// Verified in the function lab (tests/lab/ZItemTemplateAmmo_vf193_GetProjPerShot.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplateAmmo_vf193_GetProjPerShot(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x80);
}

} // namespace h2::impl
