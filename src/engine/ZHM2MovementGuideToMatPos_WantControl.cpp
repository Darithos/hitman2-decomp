// ZHM2MovementGuideToMatPos_WantControl -- 0x0052B960 -- vtable method of ZHM2MovementGuideToMatPos: wants control when the byte at this+0x20 is non-zero. The three stack arguments are ignored.
//
//   uint32_t __thiscall ZHM2MovementGuideToMatPos_WantControl(void* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0xC; EAX = (entry EAX & 0xFFFFFF00) | ([this+0x20] != 0)
//
//   mov al,[ecx+0x20] ; test al,al ; setnz al ; ret 0xC
//
// EAX AT THE RET: only AL is written (`mov al,..` then `setnz al`, no `xor eax,eax`), so bits 8..31 are the CALLER's EAX: `entryEax` (the hook stub copies the caller's EAX into EDX).
// No direct caller (vtable slot only): three stack arguments from `ret 0xC`, none read.
// Verified in the function lab (tests/lab/ZHM2MovementGuideToMatPos_WantControl.cpp; EaxThunk, all 32 bits compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZHM2MovementGuideToMatPos_WantControl(void* self, uint32_t entryEax, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    const uint8_t al = h2::rd<uint8_t>(self, 0x20);
    return (entryEax & 0xFFFFFF00u) | (al != 0u ? 1u : 0u);
}

} // namespace h2::impl
