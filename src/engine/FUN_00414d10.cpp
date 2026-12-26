// FUN_00414d10 -- 0x00414D10 -- vtable slot 71 (0x0063BE94) of the class at vtable 0x0063BD78: seed the pseudo-random generator (the state is the dword at this+0x1948, the "seeded" flag the byte at this+0x1958).
//
//   uint32_t __thiscall FUN_00414d10(void* this, uint32_t seed, uint32_t a2, uint32_t a3);     // RET 12 (a2, a3 are never read); EAX = seed (MOV EAX,[ESP+4])
//
// [this+0x1958] = 1 (byte);  [this+0x1948] = seed;  return seed;
//
// FUN_00414d30 (slot 72) is the generator that steps [this+0x1948].
// Verified in the function lab (tests/lab/FUN_00414d10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00414d10(void* self, void* /*edx*/, uint32_t seed, uint32_t /*a2*/, uint32_t /*a3*/) {
    h2::wr<uint8_t>(self, 0x1958, 1);
    h2::wr<uint32_t>(self, 0x1948, seed);
    return seed;
}

} // namespace h2::impl
