// ConstrainedParticleSystem::GetDistance -- 0x004E0C80 -- Euclidean distance between the positions (+0x0C triple) of two particles.
//
//   float __thiscall ConstrainedParticleSystem::GetDistance(ConstrainedParticleSystem* this, int index1, int index2);   // RET 8, result in ST0
//
// d[i] = (float)(p1[i] - p2[i]) is rounded to float (it goes through a float temporary), then result = sqrt(d[2]*d[2] + d[1]*d[1] + d[0]*d[0])
// at x87 precision (summed in this order). The original spills pointers into its own argument slots; that has no effect outside the function.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_GetDistance.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

float __fastcall ConstrainedParticleSystem_GetDistance(void* self, void* /*edx*/, int32_t index1, int32_t index2) {
    const uint8_t* base = static_cast<const uint8_t*>(rdp(self, 0x0F));
    const uint8_t* p1 = base + static_cast<uint32_t>(index1) * 0x34u + 0x0C;
    const uint8_t* p2 = base + static_cast<uint32_t>(index2) * 0x34u + 0x0C;
    const float d0 = static_cast<float>(static_cast<double>(rd<float>(p1, 0x0)) - rd<float>(p2, 0x0));
    const float d1 = static_cast<float>(static_cast<double>(rd<float>(p1, 0x4)) - rd<float>(p2, 0x4));
    const float d2 = static_cast<float>(static_cast<double>(rd<float>(p1, 0x8)) - rd<float>(p2, 0x8));
    return static_cast<float>(std::sqrt(static_cast<double>(d2) * d2 + static_cast<double>(d1) * d1 + static_cast<double>(d0) * d0));
}

} // namespace h2::impl
