// ZItemAmmo vtable slot 192 -- 0x00478470 -- set the dword rounds counter at +0x82 (unaligned) to `rounds`.
//
//   uint32_t __thiscall ZItemAmmo_vf192_SetRounds(ZItemAmmo* this, uint32_t rounds);      // RET 4; RETURNS `rounds` (EAX = the argument: `mov eax,[esp+4]` is the last write to EAX)
//
// Verified in the function lab (tests/lab/ZItemAmmo_vf192_SetRounds.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemAmmo_vf192_SetRounds(void* self, void* /*edx*/, uint32_t rounds) {
    wr<uint32_t>(self, 0x82, rounds);
    return rounds;
}

} // namespace h2::impl
