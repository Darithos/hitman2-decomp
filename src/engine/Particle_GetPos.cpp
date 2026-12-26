// Particle_GetPos -- 0x004DF010 -- copy the particle's position vector (this+0xC .. +0x14, three dwords) into the caller's buffer and return the buffer.
//
//   uint32_t __thiscall Particle_GetPos(void* this, uint32_t* out);       // RET 4; EAX = out
//
//   out[0] = [this+0xC] ; out[1] = [this+0x10] ; out[2] = [this+0x14] ;  return out;        // raw dword copies, load / store interleaved as in the original (out may overlap this)
//
// EAX AT THE RET: `mov eax,[esp+4]` early and never overwritten: the destination pointer. Callers: GetParticlePos / GetParticleValues (direct calls), no vtable slot.
// Verified in the function lab (tests/lab/Particle_GetPos.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall Particle_GetPos(void* self, void* /*edx*/, void* out) {
    h2::wr<uint32_t>(out, 0, h2::rd<uint32_t>(self, 0xC));
    h2::wr<uint32_t>(out, 4, h2::rd<uint32_t>(self, 0x10));
    h2::wr<uint32_t>(out, 8, h2::rd<uint32_t>(self, 0x14));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
}

} // namespace h2::impl
