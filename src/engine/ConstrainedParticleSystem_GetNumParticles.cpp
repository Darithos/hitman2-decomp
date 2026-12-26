// ConstrainedParticleSystem_GetNumParticles -- 0x004D8EF0 -- returns the dword at this+0x28 (particle count).
//
//   uint32_t __thiscall ConstrainedParticleSystem_GetNumParticles(void* this);   // RET
//
// EAX at the ret: EAX = the full dword.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_GetNumParticles.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ConstrainedParticleSystem_GetNumParticles(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x28);
}

} // namespace h2::impl
