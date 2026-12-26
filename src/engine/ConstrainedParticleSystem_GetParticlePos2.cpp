// ConstrainedParticleSystem::GetParticlePos2 -- 0x004DF600 -- copy the position triple (+0x0C..0x17) of one particle (0x34-byte records, array at this->+0x0F).
//
//   uint32_t __thiscall ConstrainedParticleSystem::GetParticlePos2(ConstrainedParticleSystem* this, int index, uint32_t* out);   // RET 8; RETURNS EAX: see below
//
// Read, write, read, write, ... in that order.
//
// EAX AT THE RET (it was `void` until 2026-10-11, but the original leaves a value in EAX): `mov eax,[eax+8]` is the third and last load, so EAX = the third dword of
// the triple (rec+0x14) as it was read, BEFORE the third store (and after the first two stores, which matter when `out` overlaps the source). It is also the dword that
// ends up in out[2].
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_GetParticlePos2.cpp, EAX compared in full). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ConstrainedParticleSystem_GetParticlePos2(void* self, void* /*edx*/, int32_t index, void* out) {
    const uint8_t* rec = static_cast<const uint8_t*>(rdp(self, 0x0F)) + static_cast<uint32_t>(index) * 0x34u;
    wr<uint32_t>(out, 0x0, rd<uint32_t>(rec, 0x0C));
    wr<uint32_t>(out, 0x4, rd<uint32_t>(rec, 0x10));
    const uint32_t z = rd<uint32_t>(rec, 0x14);
    wr<uint32_t>(out, 0x8, z);
    return z;                                                      // MOV EAX,[EAX+8] ; MOV [ECX+8],EAX ; RET 8
}

} // namespace h2::impl
