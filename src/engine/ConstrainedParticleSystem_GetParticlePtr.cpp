// ConstrainedParticleSystem_GetParticlePtr -- 0x004D8EC0 -- returns the unaligned dword at this+0x0F (particle array pointer).
//
//   uint32_t __thiscall ConstrainedParticleSystem_GetParticlePtr(void* this);   // RET
//
// EAX at the ret: EAX = the full dword.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_GetParticlePtr.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ConstrainedParticleSystem_GetParticlePtr(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0xF);
}

} // namespace h2::impl
