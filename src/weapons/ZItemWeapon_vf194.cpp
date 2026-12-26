// ZItemWeapon vtable slot 194 -- 0x00477D00 -- copy the 3-component vector at +0x86 / +0x8A / +0x8E to `out`; return whether any component is non-zero.
// 
//   bool __thiscall ZItemWeapon_vf194(ZItemWeapon* this, float out[3]);      // RET 4
// 
// The first two components are copied as raw dwords, the third goes through the x87 stack (FLD / FST), which turns a signalling NaN into a quiet
// one. The zero tests compare the stored x and y, and the third value, with 0.0 (-0.0 == 0.0; a NaN is "not zero").
//
// Verified in the function lab (tests/lab/ZItemWeapon_vf194.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZItemWeapon_vf194(void* self, void* /*edx*/, void* out) {
    wr<uint32_t>(out, 0, rd<uint32_t>(self, 0x86));
    wr<uint32_t>(out, 4, rd<uint32_t>(self, 0x8A));
    const uint32_t zBits = h2::x87QuietF32(rd<uint32_t>(self, 0x8E));
    wr<uint32_t>(out, 8, zBits);
    float z;
    std::memcpy(&z, &zBits, sizeof z);
    const bool allZero = rd<float>(out, 0) == 0.0f && rd<float>(out, 4) == 0.0f && z == 0.0f;
    return !allZero;
}

} // namespace h2::impl
