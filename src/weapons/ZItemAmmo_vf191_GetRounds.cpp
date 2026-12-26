// ZItemAmmo_vf191_GetRounds -- 0x00478460 -- getter: returns the dword at this+0x82.
//
//   uint32_t __thiscall ZItemAmmo_vf191_GetRounds(void* this);   // RET
//
// EAX at return: EAX = the dword at this+0x82 (full).
// Verified in the function lab (tests/lab/ZItemAmmo_vf191_GetRounds.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZItemAmmo_vf191_GetRounds(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x82);
}

} // namespace h2::impl
