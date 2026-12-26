// ConstrainedParticleSystem_SetNumTris -- 0x004D8F90 -- stores its argument at this+0x51 (unaligned dword) and returns it in EAX (the value was loaded into EAX).
//
//   uint32_t __thiscall ConstrainedParticleSystem_SetNumTris(void* this, uint32_t value);   // RET 4
//
// EAX at the ret: EAX = the stored value.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_SetNumTris.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ConstrainedParticleSystem_SetNumTris(void* self, void* /*edx*/, uint32_t value) {
    h2::wr<uint32_t>(self, 0x51, value);
    return value;
}

} // namespace h2::impl
