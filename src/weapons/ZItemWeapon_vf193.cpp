// ZItemWeapon vtable slot 193 -- 0x00476FA0 -- copy a 3-component vector (12 bytes) into +0x86 / +0x8A / +0x8E.
// 
//   uint32_t __thiscall ZItemWeapon_vf193(ZItemWeapon* this, const uint32_t v[3]);   // RET 4; raw dword copies, in this order
//
// RETURNS (EAX) the third dword v[2], as it was read AFTER the first two stores (the original ends with MOV EAX,[v+8]); callers use it.
// It is also the value stored at +0x8E.
//
// Verified in the function lab (tests/lab/ZItemWeapon_vf193.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemWeapon_vf193(void* self, void* /*edx*/, const void* v) {
    wr<uint32_t>(self, 0x86, rd<uint32_t>(v, 0));
    wr<uint32_t>(self, 0x8A, rd<uint32_t>(v, 4));
    const uint32_t z = rd<uint32_t>(v, 8);
    wr<uint32_t>(self, 0x8E, z);
    return z;
}

} // namespace h2::impl
