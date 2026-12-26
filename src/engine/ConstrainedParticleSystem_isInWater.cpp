// ConstrainedParticleSystem_isInWater -- 0x004D8F70 -- `mov al,[this+8]`: defines ONLY AL, bits 8..31 of EAX stay the caller's EAX on entry.
//
//   uint32_t __thiscall ConstrainedParticleSystem_isInWater(void* this);   // RET; only AL defined (hook parameter entryEax)
//
// EAX at the ret: AL = byte, EAX bits 8..31 = caller's EAX.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_isInWater.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ConstrainedParticleSystem_isInWater(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | (uint32_t)h2::rd<uint8_t>(self, 0x8);
}

} // namespace h2::impl
