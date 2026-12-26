// ParticleSystem_dtor -- 0x004D8E20 -- ParticleSystem destructor: store the vtable pointer 0x00653A44 at this+0; EAX is never written.
//
//   uint32_t __thiscall ParticleSystem_dtor(ParticleSystem* this);   // RET; EAX = caller's EAX on entry (hook parameter entryEax)
//
// EAX at the ret: EAX never written: the caller's EAX on entry.
// Verified in the function lab (tests/lab/ParticleSystem_dtor.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ParticleSystem_dtor(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x00, 0x653A44);
    return entryEax;
}

} // namespace h2::impl
