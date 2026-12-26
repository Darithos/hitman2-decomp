// ConstrainedParticleSystem::TranslateParticlePosAndOld -- 0x004DF4E0 -- add a 3-vector to the position (+0x0C) and old position (+0x18) of one particle.
//
//   uint32_t __thiscall ConstrainedParticleSystem::TranslateParticlePosAndOld(ConstrainedParticleSystem* this, int index, const float* delta);   // RET 8; RETURNS index * 0x34
//
// rec = (this->+0x0F) + index * 0x34. For each of the two 3-float vectors v (at rec+0x0C, then, with the array pointer read again, at rec+0x18): all
// three sums v[i] + delta[i] are computed first (x87 precision) and then stored as floats, so a delta that overlaps v is read before it is changed.
// The original spills temporaries into its own argument slots; that has no effect outside the function.
// EAX: the original loads `index` into EAX and multiplies it by 0x34 (imul eax,eax,0x34) at the start; EAX is never written again (the x87 code and the
// ESI/ECX/EDX temporaries do not touch it, no FNSTSW), so it RETURNS the byte offset index * 0x34 (a plain integer, not a pointer); callers may read it.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_TranslateParticlePosAndOld.cpp, EAX compared in full). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

static void cps_add3(void* v, const void* delta) {
    const double x = static_cast<double>(rd<float>(v, 0x0)) + rd<float>(delta, 0x0);
    const double y = static_cast<double>(rd<float>(v, 0x4)) + rd<float>(delta, 0x4);
    const double z = static_cast<double>(rd<float>(v, 0x8)) + rd<float>(delta, 0x8);
    wr<float>(v, 0x0, static_cast<float>(x));
    wr<float>(v, 0x4, static_cast<float>(y));
    wr<float>(v, 0x8, static_cast<float>(z));
}

uint32_t __fastcall ConstrainedParticleSystem_TranslateParticlePosAndOld(void* self, void* /*edx*/, int32_t index, const void* delta) {
    const uint32_t off = static_cast<uint32_t>(index) * 0x34u;
    cps_add3(static_cast<uint8_t*>(rdp(self, 0x0F)) + off + 0x0C, delta);
    cps_add3(static_cast<uint8_t*>(rdp(self, 0x0F)) + off + 0x18, delta);
    return off;
}

} // namespace h2::impl
