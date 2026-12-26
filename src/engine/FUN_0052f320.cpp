// FUN_0052f320 -- 0x0052F320 (briefingmenu.cpp; non-virtual helper of CBriefingMenu, called from OnCommand / FUN_0052eb30 / FrameUpdate) -- set the byte flag this+0x67C to 1.
//
//   uint32_t __thiscall FUN_0052f320(void* this);              // plain RET, no stack argument; EAX = the CALLER's EAX (the function never writes EAX)
//
//   byte[this + 0x67C] = 1;                                     // `mov byte ptr [ecx+0x67c],1 ; ret`
//   return;                                                     // EAX untouched: `entryEax` (the hook stub copies the caller's EAX into EDX)
//
// Convention from the asm (ECX = this read as a base, no stack argument, plain RET) and the three direct callers.
// Verified in the function lab (tests/lab/FUN_0052f320.cpp: the original is entered through lab::EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0052f320(void* self, uint32_t entryEax) {
    h2::wr<uint8_t>(self, 0x67C, 1);
    return entryEax;
}

} // namespace h2::impl
