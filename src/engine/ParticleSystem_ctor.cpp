// ParticleSystem_ctor -- 0x004D8E30 -- ParticleSystem default constructor: store the vtable pointer 0x00653A44 at this+0 and return this.
//
//   uint32_t __thiscall ParticleSystem_ctor(ParticleSystem* this);   // RET
//
// EAX at the ret: EAX = this (mov eax,ecx before the store).
// Verified in the function lab (tests/lab/ParticleSystem_ctor.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ParticleSystem_ctor(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x00, 0x653A44);
    return (uint32_t)(uintptr_t)self;
}

} // namespace h2::impl
