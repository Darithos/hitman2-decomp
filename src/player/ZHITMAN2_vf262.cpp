// ZHITMAN2_vf262 -- 0x00511B40 -- flag test: AL = ((byte at this+0x440) & 0x19) != 0.
//
//   uint32_t __thiscall ZHITMAN2_vf262(void* this);   // RET
//
// EAX at return: only AL is written (TEST byte; SETNZ AL, no XOR EAX,EAX before): EAX bits 8..31 are the CALLER's EAX on entry -> (entryEax & 0xFFFFFF00) | (0/1).
// Verified in the function lab (tests/lab/ZHITMAN2_vf262.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZHITMAN2_vf262(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | ((rd<uint8_t>(self, 0x440) & 0x19u) != 0u ? 1u : 0u);
}

} // namespace h2::impl
