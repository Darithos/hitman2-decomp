// ConstrainedParticleSystem_SetTrisPtr -- 0x004D8FB0 -- stores its argument at this+0x55 (unaligned dword) and returns it in EAX (the value was loaded into EAX).
//
//   uint32_t __thiscall ConstrainedParticleSystem_SetTrisPtr(void* this, uint32_t value);   // RET 4
//
// EAX at the ret: EAX = the stored value.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_SetTrisPtr.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ConstrainedParticleSystem_SetTrisPtr(void* self, void* /*edx*/, uint32_t value) {
    h2::wr<uint32_t>(self, 0x55, value);
    return value;
}

} // namespace h2::impl
