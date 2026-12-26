// ParticleSystem_operator_assign -- 0x004D8E50 -- ParticleSystem::operator=: copies nothing, ignores its argument, returns this.
//
//   uint32_t __thiscall ParticleSystem_operator_assign(ParticleSystem* this, const ParticleSystem* src);   // RET 4
//
// EAX at the ret: EAX = this.
// Verified in the function lab (tests/lab/ParticleSystem_operator_assign.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ParticleSystem_operator_assign(void* self, void* /*edx*/, const void* /*src*/) {
    return (uint32_t)(uintptr_t)self;
}

} // namespace h2::impl
