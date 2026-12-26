// Particle_SetVel -- 0x004DF030 -- copy a 3-dword vector from the caller's buffer into the particle's velocity (this+0x24 .. +0x2C).
//
//   uint32_t __thiscall Particle_SetVel(void* this, const uint32_t* v);      // RET 4; EAX = v[2] (the dword loaded last)
//
//   [this+0x24] = v[0] ; [this+0x28] = v[1] ; [this+0x2C] = v[2] ;  return v[2];            // raw dword copies, load / store interleaved as in the original (v may overlap this)
//
// EAX AT THE RET: the last `mov eax,[eax+8]` (v[2], read AFTER the first two stores) stays in EAX. Caller: SetParticleVel (direct call), no vtable slot.
// Verified in the function lab (tests/lab/Particle_SetVel.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall Particle_SetVel(void* self, void* /*edx*/, const void* v) {
    h2::wr<uint32_t>(self, 0x24, h2::rd<uint32_t>(v, 0));
    h2::wr<uint32_t>(self, 0x28, h2::rd<uint32_t>(v, 4));
    const uint32_t z = h2::rd<uint32_t>(v, 8);
    h2::wr<uint32_t>(self, 0x2C, z);
    return z;
}

} // namespace h2::impl
