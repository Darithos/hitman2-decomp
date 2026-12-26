// FUN_00614b90 -- 0x00614B90 -- (ragdoll2.cpp) reset a 20-odd byte settings block at this+0x14: enable flag = 1, three words, second flag = 1.
//
//   uint32_t __thiscall FUN_00614b90(void* this);      // plain RET, no stack argument, ECX read; EAX = (caller's EAX & 0xFFFFFF00) | 1 (only AL is written)
//
//   mov al,1 ; [this+0x14] = al ; [this+0x16] = 0x3E8 ; [this+0x1A] = 0x43160000 (150.0f) ; [this+0x1E] = 0x44BB8000 (1500.0f) ; [this+0x22] = 0 ; [this+0x15] = al ; ret
// The dwords at +0x16 / +0x1A / +0x1E / +0x22 are unaligned (packed struct): written byte-exact with h2::wr. Same four stores as the tail of FUN_00614bc0.
// EAX AT THE RET: `mov al,1` is the only write to EAX: entryEax (the hook stub passes the caller's EAX in EDX), result (entryEax & 0xFFFFFF00) | 1.
// Verified in the function lab (tests/lab/FUN_00614b90.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00614b90(void* self, uint32_t entryEax) {
    const uint8_t al = 1;
    h2::wr<uint8_t>(self, 0x14, al);
    h2::wr<uint32_t>(self, 0x16, 0x3E8u);
    h2::wr<uint32_t>(self, 0x1A, 0x43160000u);
    h2::wr<uint32_t>(self, 0x1E, 0x44BB8000u);
    h2::wr<uint32_t>(self, 0x22, 0u);
    h2::wr<uint8_t>(self, 0x15, al);
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
