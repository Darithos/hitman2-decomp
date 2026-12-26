// FUN_0040ad70 -- 0x0040AD70 -- test-and-clear a flag byte: return the byte at this+0x19 in AL and set it to 0.
//
//   uint32_t __thiscall FUN_0040ad70(void* this);                   // plain RET, no stack argument (caller 0x0040941A: `mov ecx,[ecx+4] ; call`, EAX unused there)
//
//   al = [this+0x19] ; [this+0x19] = 0 ; return al ;
// EAX AT THE RET: only AL is written (`mov al,[ecx+0x19]`), so EAX = (caller's EAX & 0xFFFFFF00) | al: `entryEax` (the hook stub passes the caller's EAX in EDX).
// Verified in the function lab (tests/lab/FUN_0040ad70.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040ad70(void* self, uint32_t entryEax) {
    const uint8_t al = h2::rd<uint8_t>(self, 0x19);
    h2::wr<uint8_t>(self, 0x19, 0u);
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
