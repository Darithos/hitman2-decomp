// ConstrainedParticleSystem::SetParticleMass -- 0x004D8F50 -- store the mass float at +0x30 of particle `index` (0x34-byte records, array at this->+0x0F).
//
//   uint32_t __thiscall ConstrainedParticleSystem::SetParticleMass(ConstrainedParticleSystem* this, int index, float mass);   // RET 8; RETURNS index * 0x34
//
// The original loads the float with FLD and stores it with FSTP (a signalling NaN comes out quiet).
// EAX: the original loads `index` into EAX, multiplies it by 0x34 (imul eax,eax,0x34) and uses it as the byte offset of the record; nothing writes EAX
// afterwards (the FSTP does not touch it), so it RETURNS the byte offset index * 0x34 (a plain integer, not a pointer); callers may read it.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_SetParticleMass.cpp, EAX compared in full). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ConstrainedParticleSystem_SetParticleMass(void* self, void* /*edx*/, int32_t index, uint32_t massBits) {
    float mass;
    std::memcpy(&mass, &massBits, sizeof mass);
    const uint32_t off = static_cast<uint32_t>(index) * 0x34u;
    uint8_t* rec = static_cast<uint8_t*>(rdp(self, 0x0F)) + off;
    wr<float>(rec, 0x30, mass);
    return off;
}

} // namespace h2::impl
