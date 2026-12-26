// FUN_005f9340 -- 0x005F9340 -- clear two dwords: this+0x810 = 0 and this+0x80C = 0.
//
//   uint32_t __thiscall FUN_005f9340(void* this);                   // plain RET, no stack argument; EAX = 0 (`xor eax,eax`: all of EAX)
//
//   [this+0x810] = 0 ; [this+0x80C] = 0 ; return 0 ;
// Direct callers: FUN_005f8da0 at 0x005F8DA5 (`call`, result ignored there) and FUN_005f9310 at 0x005F9334 (`jmp`: a tail call, the caller returns this function's EAX = 0).
// Verified in the function lab (tests/lab/FUN_005f9340.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f9340(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x810, 0u);
    h2::wr<uint32_t>(self, 0x80C, 0u);
    return 0u;
}

} // namespace h2::impl
