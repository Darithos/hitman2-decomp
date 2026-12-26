// ZItemWeapon vtable slot 200 -- 0x00475BF0 -- setter: stores a dword argument at this+0x82.
//
//   uint32_t __thiscall ZItemWeapon_vf200(ZItemWeapon* this, uint32_t value);   // RET 4
//
// Original: `mov eax,[esp+4] ; mov [ecx+0x82],eax ; ret 4`. EAX = the argument (full dword); the store is unaligned (odd offset).
// Verified in the function lab (tests/lab/ZItemWeapon_vf200.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZItemWeapon_vf200(void* self, void* /*edx*/, uint32_t value) {
    wr<uint32_t>(self, 0x82, value);
    return value;
}

} // namespace h2::impl
