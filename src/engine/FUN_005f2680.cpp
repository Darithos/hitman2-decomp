// FUN_005f2680 -- 0x005F2680 -- byte setter: this+0xA279 = (byte)a1 (slot 1 of the interface vtable at 0x00661D98, data ref only).
//
//   uint32_t __thiscall FUN_005f2680(void* this, uint8_t a1);   // RET 4; no direct caller (vtable slot only): convention read from the asm (ECX = receiver, one stack argument of which only the low byte is read)
//
//   al = (byte)a1 ; [this+0xA279] = al ; return al ;
// EAX AT THE RET: only AL is written (`mov al,[esp+4]`): EAX = (caller's EAX & 0xFFFFFF00) | al: `entryEax` (the hook stub passes the caller's EAX in EDX).
// Verified in the function lab (tests/lab/FUN_005f2680.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f2680(void* self, uint32_t entryEax, uint32_t a1) {
    const uint8_t al = (uint8_t)a1;
    h2::wr<uint8_t>(self, 0xA279, al);
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
