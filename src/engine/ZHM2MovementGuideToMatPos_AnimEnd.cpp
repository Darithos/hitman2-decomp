// ZHM2MovementGuideToMatPos_AnimEnd -- 0x0052B9E0 -- vtable method of ZHM2MovementGuideToMatPos: the animation ended. Clear the byte at this+0x20 and, when the pointer at this+0x5A is
// non-null, set the byte it points to to 1.
//
//   uint32_t __thiscall ZHM2MovementGuideToMatPos_AnimEnd(void* this);   // plain RET, no stack argument; EAX = the caller's EAX unchanged (never written)
//
//   byte [this+0x20] = 0 ; p = dword [this+0x5A] (unaligned) ; if (p) byte [p] = 1 ;      (the store at +0x20 comes first: p may point at this+0x20)
//
// EAX AT THE RET: never written on either path, so the CALLER's EAX comes back: `entryEax` (the hook stub copies the caller's EAX into EDX). No direct caller (vtable slot only).
// Verified in the function lab (tests/lab/ZHM2MovementGuideToMatPos_AnimEnd.cpp; EaxThunk, all 32 bits compared; the aliasing case p == this+0x20 is driven). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZHM2MovementGuideToMatPos_AnimEnd(void* self, uint32_t entryEax) {
    h2::wr<uint8_t>(self, 0x20, 0u);
    void* const p = h2::rdp(self, 0x5A);
    if (p) h2::wr<uint8_t>(p, 0, 1u);
    return entryEax;
}

} // namespace h2::impl
