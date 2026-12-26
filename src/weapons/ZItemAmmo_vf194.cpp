// ZItemAmmo vtable slot 194 -- 0x004784A0 -- subtract `amount` from the dword counter at +0x82 (wraps like the original).
// 
//   uint32_t __thiscall ZItemAmmo_vf194(ZItemAmmo* this, uint32_t amount);            // RET 4; RETURNS `amount` (EAX = the argument; callers use it)
//
// Verified in the function lab (tests/lab/ZItemAmmo_vf194.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemAmmo_vf194(void* self, void* /*edx*/, uint32_t amount) {
    wr<uint32_t>(self, 0x82, rd<uint32_t>(self, 0x82) - amount);
    return amount;
}

} // namespace h2::impl
