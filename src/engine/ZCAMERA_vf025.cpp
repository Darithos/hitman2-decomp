// ZCAMERA_vf025 -- 0x005FAA80 -- `mov al,1; ret`: returns true in AL only; EAX bits 8..31 stay the CALLER's.
//
//   uint32_t __thiscall ZCAMERA_vf025(void* this);   // RET
//   EAX = (entry EAX & 0xFFFFFF00) | 1 (only AL written: `entryEax`)
// Verified in the function lab (tests/lab/ZCAMERA_vf025.cpp), full EAX and ESP balance of the `RET` compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZCAMERA_vf025(void* /*self*/, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
