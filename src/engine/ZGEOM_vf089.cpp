// ZGEOM_vf089 -- 0x005D6090 -- XOR AL,AL; RET 8: clears only AL.
//
//   uint32_t __thiscall ZGEOM_vf089(void* this, uint32_t a1, uint32_t a2);   // RET 0x8
//
// EAX at return: only AL is written (0): EAX bits 8..31 are the CALLER's EAX on entry -> `entryEax & 0xFFFFFF00`.
// The 2 stack arguments popped by the RET, never read.
// Verified in the function lab (tests/lab/ZGEOM_vf089.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZGEOM_vf089(void* /*self*/, uint32_t entryEax, uint32_t /*a1*/, uint32_t /*a2*/) {
    return entryEax & 0xFFFFFF00u;
}

} // namespace h2::impl
