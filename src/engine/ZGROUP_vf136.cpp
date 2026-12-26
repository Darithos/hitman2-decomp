// ZGROUP_vf136 -- 0x00456190 -- XOR AL,AL; RET 24: clears only AL.
//
//   uint32_t __thiscall ZGROUP_vf136(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);   // RET 0x18
//
// EAX at return: only AL is written (0): EAX bits 8..31 are the CALLER's EAX on entry -> `entryEax & 0xFFFFFF00`.
// The 6 stack arguments popped by the RET, never read.
// Verified in the function lab (tests/lab/ZGROUP_vf136.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZGROUP_vf136(void* /*self*/, uint32_t entryEax, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/, uint32_t /*a5*/, uint32_t /*a6*/) {
    return entryEax & 0xFFFFFF00u;
}

} // namespace h2::impl
