// ZItemTemplateWeapon vtable slot 208 -- 0x00475950 -- ComputeImpactAtDistance: impact (+0xD8) falls off linearly between near (+0xCC) and far (+0xD0).
// 
//   float __thiscall ZItemTemplateWeapon_vf208_ComputeImpactAtDistance(ZItemTemplateWeapon* this, void* unused, float distance);   // RET 8, ST0
// 
//   distance <= near : 1.0 * impact          far < distance : 0.0 * impact          otherwise (1.0 - (d - near) / (far - near)) * impact
// The first stack argument is not used. Constants 1.0 @0x63B7E8 and 0.0 @0x63B7F0.
//
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf208_ComputeImpactAtDistance.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

float __fastcall ZItemTemplateWeapon_vf208_ComputeImpactAtDistance(void* self, void* /*edx*/, void* /*unused*/, float distance) {
    const float nearR = rd<float>(self, 0xCC);
    const float farR = rd<float>(self, 0xD0);
    const float impact = rd<float>(self, 0xD8);
    if (distance <= nearR) return 1.0f * impact;
    if (farR < distance) return 0.0f * impact;
    return (1.0f - (distance - nearR) / (farR - nearR)) * impact;
}

} // namespace h2::impl
