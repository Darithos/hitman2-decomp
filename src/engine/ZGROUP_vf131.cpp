// ZGROUP_vf131 -- 0x00486160 -- XOR AL,AL; RET 4: clears only AL.
//
//   uint32_t __thiscall ZGROUP_vf131(void* this, uint32_t a1);   // RET 0x4
//
// EAX at return: only AL is written (0): EAX bits 8..31 are the CALLER's EAX on entry -> `entryEax & 0xFFFFFF00`.
// The 1 stack argument popped by the RET, never read.
// Verified in the function lab (tests/lab/ZGROUP_vf131.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZGROUP_vf131(void* /*self*/, uint32_t entryEax, uint32_t /*a1*/) {
    return entryEax & 0xFFFFFF00u;
}

} // namespace h2::impl
