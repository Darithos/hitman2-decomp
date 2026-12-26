// ZItemWeapon vtable slot 202 -- 0x00475C00 -- getter: returns the dword at this+0xCB.
//
//   uint32_t __thiscall ZItemWeapon_vf202(ZItemWeapon* this);   // RET; no stack arguments
//
// Original: `mov eax,[ecx+0xCB] ; ret`. EAX = the full dword at this+0xCB (read unaligned if the offset is odd); nothing is written.
// Verified in the function lab (tests/lab/ZItemWeapon_vf202.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZItemWeapon_vf202(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0xCB);
}

} // namespace h2::impl
