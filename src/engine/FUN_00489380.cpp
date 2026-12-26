// FUN_00489380 -- 0x00489380 -- reset four fields of an event-class object (called from Init 0x004893CF and FUN_00489B00).
//
//   uint32_t __thiscall FUN_00489380(void* this);      // plain RET, no stack argument; EAX = the CALLER's EAX with bits 0..7 cleared
//
//   xor al,al ; [this+0x88] = al (byte 0) ; [this+0x90] = 3 (dword) ; [this+0x8D] = al (byte 0) ; [this+0x84] = 2 (dword) ; ret
// EAX (R1): `xor al,al` writes only AL, nothing else writes EAX: EAX = (entry EAX & 0xFFFFFF00) -> `entryEax` (the hook stub copies the caller's EAX into EDX).
// Convention: ECX = this (written through, never read first), no stack argument read, plain RET; both callers are plain `call`s with ECX loaded.
// Verified in the function lab (tests/lab/FUN_00489380.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00489380(void* self, uint32_t entryEax) {
    h2::wr<uint8_t>(self, 0x88, 0);
    h2::wr<uint32_t>(self, 0x90, 3u);
    h2::wr<uint8_t>(self, 0x8D, 0);
    h2::wr<uint32_t>(self, 0x84, 2u);
    return entryEax & 0xFFFFFF00u;
}

} // namespace h2::impl
