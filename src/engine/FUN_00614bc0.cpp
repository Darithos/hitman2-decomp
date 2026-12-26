// FUN_00614bc0 -- 0x00614BC0 -- (ragdoll2.cpp) set the enable byte at this+0x14; when it goes from 0 to non-zero, reset the settings words at +0x16..+0x26.
//
//   uint32_t __thiscall FUN_00614bc0(void* this, uint8_t enable);     // RET 4 (the byte is read from [esp+4]); EAX = (caller's EAX & 0xFFFFFF00) | enable
//
//   old = [this+0x14] ; [this+0x14] = enable ;
//   if (old == 0 && enable != 0) { [this+0x16] = 0x3E8 ; [this+0x1A] = 0x43160000 ; [this+0x1E] = 0x44BB8000 ; [this+0x22] = 0 ; }
// Only the low byte of the stack argument is used. The dwords are unaligned (packed struct).
// EAX AT THE RET: the only EAX writes are `mov al,[ecx+0x14]` and `mov al,[esp+4]`, so on every path EAX = (entry EAX & 0xFFFFFF00) | (arg & 0xFF): entryEax.
// Verified in the function lab (tests/lab/FUN_00614bc0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00614bc0(void* self, uint32_t entryEax, uint32_t enable) {
    const uint8_t old = h2::rd<uint8_t>(self, 0x14);
    const uint8_t al = static_cast<uint8_t>(enable);
    h2::wr<uint8_t>(self, 0x14, al);
    if (old == 0 && al != 0) {
        h2::wr<uint32_t>(self, 0x16, 0x3E8u);
        h2::wr<uint32_t>(self, 0x1A, 0x43160000u);
        h2::wr<uint32_t>(self, 0x1E, 0x44BB8000u);
        h2::wr<uint32_t>(self, 0x22, 0u);
    }
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
