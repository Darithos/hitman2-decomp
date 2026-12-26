// ConstrainedParticleSystem_GetNumTris -- 0x004D8F80 -- returns the unaligned dword at this+0x51 (triangle count).
//
//   uint32_t __thiscall ConstrainedParticleSystem_GetNumTris(void* this);   // RET
//
// EAX at the ret: EAX = the full dword.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_GetNumTris.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ConstrainedParticleSystem_GetNumTris(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x51);
}

} // namespace h2::impl
