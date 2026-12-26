// FUN_005b7900 -- 0x005B7900 -- toggle a boolean byte: [this+4] = ([this+4] == 0).
//
//   uint32_t __thiscall FUN_005b7900(void* this);                   // plain RET, no stack argument; vtable slot only (0x0065F560), no direct caller
//
//   al = [this+4] ; al = (al == 0) ; [this+4] = al ;                // test al,al ; setz al (no preceding xor eax,eax)
// EAX AT THE RET: only AL is written, so EAX = (caller's EAX & 0xFFFFFF00) | al: `entryEax` (the hook stub passes the caller's EAX in EDX).
// Verified in the function lab (tests/lab/FUN_005b7900.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b7900(void* self, uint32_t entryEax) {
    const uint8_t al = h2::rd<uint8_t>(self, 4) == 0 ? 1u : 0u;
    h2::wr<uint8_t>(self, 4, al);
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
