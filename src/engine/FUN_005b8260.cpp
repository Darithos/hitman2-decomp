// FUN_005b8260 -- 0x005B8260 -- if the first argument is 0x10, clear the byte at this+5.
//
//   uint32_t __thiscall FUN_005b8260(void* this, uint32_t a1, uint32_t a2);     // RET 8 (a2 is not read); vtable slot only (0x0065F548), no direct caller
//
//   if (a1 == 0x10) [this+5] = 0 ;
//
// EAX AT THE RET: the function NEVER writes EAX (`cmp [esp+4],0x10 ; jnz ret ; mov byte [ecx+5],0 ; ret 8`), so it returns the CALLER's EAX unchanged: `entryEax` (the hook stub passes
// the caller's EAX in EDX; the parameter named `a1` below is the first STACK argument, the compared one).
// Verified in the function lab (tests/lab/FUN_005b8260.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b8260(void* self, uint32_t entryEax, uint32_t a1, uint32_t /*a2*/) {
    if (a1 == 0x10u) h2::wr<uint8_t>(self, 5, 0u);
    return entryEax;
}

} // namespace h2::impl
