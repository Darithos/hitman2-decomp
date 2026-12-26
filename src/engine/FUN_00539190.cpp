// FUN_00539190 -- 0x00539190 (guimain.cpp; called from End at 0x00535A2D) -- clear the dword counter/pointer this+0x16C (`mov dword ptr [ecx+0x16c],0 ; ret`).
//
//   uint32_t __thiscall FUN_00539190(void* this);              // plain RET, no stack argument; EAX = the CALLER's EAX (the function never writes EAX)
//
//   dword[this + 0x16C] = 0;
//   return;                                                     // EAX untouched: `entryEax` (the hook stub copies the caller's EAX into EDX)
//
// Convention from the asm (ECX = this read as a base, no stack argument, plain RET) and the single direct caller.
// Verified in the function lab (tests/lab/FUN_00539190.cpp: the original is entered through lab::EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00539190(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x16C, 0u);
    return entryEax;
}

} // namespace h2::impl
