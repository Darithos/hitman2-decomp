// ConstrainedParticleSystem::TranslateAllPosAndOld -- 0x004E0D00 -- add a 3-vector to the position (+0x0C) and old position (+0x18) of every particle.
//
//   void* __thiscall ConstrainedParticleSystem::TranslateAllPosAndOld(ConstrainedParticleSystem* this, const float* delta);   // RET 4; RETURNS EAX: see below
//
// Particles: 0x34-byte records at (this->+0x0F), signed count at this->+0x28 (read again after every particle). For each particle and each of its two
// vectors the three sums v[i] + delta[i] are computed first (x87 precision), then stored as floats; delta is read afresh each time.
//
// EAX AT THE RET (it was `void` until 2026-10-11, but the original leaves a pointer in EAX): `mov eax,[edi+0xf]` loads the array pointer BEFORE the count test, and the loop
// keeps EAX = (record pointer + 0x18) which it advances by 0x34 per particle (no x87 status word is read into EAX):
//   count <= 0   -> EAX = the array pointer (this->+0x0F), unchanged;
//   n >= 1 particles processed -> EAX = array + 0x18 + 0x34 * n   (n = the number of iterations: the count is re-read after each particle).
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_TranslateAllPosAndOld.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

static void cps_all_add3(void* v, const void* delta) {
    const double x = static_cast<double>(rd<float>(v, 0x0)) + rd<float>(delta, 0x0);
    const double y = static_cast<double>(rd<float>(v, 0x4)) + rd<float>(delta, 0x4);
    const double z = static_cast<double>(rd<float>(v, 0x8)) + rd<float>(delta, 0x8);
    wr<float>(v, 0x0, static_cast<float>(x));
    wr<float>(v, 0x4, static_cast<float>(y));
    wr<float>(v, 0x8, static_cast<float>(z));
}

void* __fastcall ConstrainedParticleSystem_TranslateAllPosAndOld(void* self, void* /*edx*/, const void* delta) {
    uint8_t* rec = static_cast<uint8_t*>(rdp(self, 0x0F));
    if (rd<int32_t>(self, 0x28) <= 0) return rec;                           // EAX = the array pointer
    int32_t i = 0;
    do {
        cps_all_add3(rec + 0x0C, delta);
        cps_all_add3(rec + 0x18, delta);
        rec += 0x34;
        ++i;
    } while (i < rd<int32_t>(self, 0x28));
    return rec + 0x18;                                                      // EAX = array + 0x18 + 0x34 * n (the original's running pointer)
}

} // namespace h2::impl
