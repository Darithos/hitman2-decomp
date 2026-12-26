// ZHM2MovementGuide_DisableUpperBody -- 0x0052C6B0 -- vtable method of ZHM2MovementGuide: the upper body is disabled when the byte at this+0x48F is zero.
//
//   uint32_t __thiscall ZHM2MovementGuide_DisableUpperBody(void* this);   // plain RET, no stack argument; EAX = (entry EAX & 0xFFFFFF00) | ([this+0x48F] == 0)
//
//   mov al,[ecx+0x48F] ; test al,al ; setz al ; ret
//
// EAX AT THE RET: only AL is written (`mov al,..` then `setz al`, no `xor eax,eax`), so bits 8..31 are the CALLER's EAX: `entryEax` (the hook stub copies the caller's EAX into EDX).
// No direct caller (vtable slot only).
// Verified in the function lab (tests/lab/ZHM2MovementGuide_DisableUpperBody.cpp; EaxThunk, all 32 bits compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZHM2MovementGuide_DisableUpperBody(void* self, uint32_t entryEax) {
    const uint8_t al = h2::rd<uint8_t>(self, 0x48F);
    return (entryEax & 0xFFFFFF00u) | (al == 0u ? 1u : 0u);
}

} // namespace h2::impl
