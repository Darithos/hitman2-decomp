// ConstrainedParticleSystem_GetTrisPtr -- 0x004D8FA0 -- returns the unaligned dword at this+0x55 (triangle array pointer).
//
//   uint32_t __thiscall ConstrainedParticleSystem_GetTrisPtr(void* this);   // RET
//
// EAX at the ret: EAX = the full dword.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_GetTrisPtr.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ConstrainedParticleSystem_GetTrisPtr(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x55);
}

} // namespace h2::impl
