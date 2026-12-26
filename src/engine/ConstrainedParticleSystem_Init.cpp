// ConstrainedParticleSystem_Init -- 0x00403FE0 -- does nothing: a bare `RET`. It never writes EAX, so EAX at return is the CALLER's EAX on entry.
//
//   uint32_t __thiscall ConstrainedParticleSystem_Init(void* this);   // RET
//   EAX = the caller's EAX on entry (`entryEax`; the hook stub copies it into EDX)
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_Init.cpp), full EAX and ESP balance of the `RET` compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ConstrainedParticleSystem_Init(void* /*self*/, uint32_t entryEax) {
    return entryEax;
}

} // namespace h2::impl
