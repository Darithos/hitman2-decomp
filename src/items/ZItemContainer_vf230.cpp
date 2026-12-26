// ZItemContainer_vf230 -- 0x00479750 -- getter: loads the byte at this+0x114 into AL.
//
//   uint32_t __thiscall ZItemContainer_vf230(void* this);   // RET
//
// EAX at return: only AL is written (MOV AL,[this+0x114]): EAX bits 8..31 are the CALLER's EAX on entry -> (entryEax & 0xFFFFFF00) | byte.
// Verified in the function lab (tests/lab/ZItemContainer_vf230.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZItemContainer_vf230(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | rd<uint8_t>(self, 0x114);
}

} // namespace h2::impl
