// FUN_0051bb40 -- 0x0051BB40 -- ZHITMAN2: clear the two flag bytes at +0x112E and +0x1174 (callers 0x0052619B, 0x0051BB1B, 0x00525E34: `mov ecx,this ; call`).
//
//   uint32_t __thiscall FUN_0051bb40(void* this);        // plain RET, no stack argument; EAX = (caller's EAX & 0xFFFFFF00) | 0
//
//   al = 0 ;  this->0x112E = al ;  this->0x1174 = al ;
//
// EAX AT THE RET: only AL is written (`xor al,al`): bits 8..31 are the CALLER's, so `uint32_t entryEax` (the hook stub passes the caller's EAX in EDX) and the result is
// entryEax & 0xFFFFFF00.
// Verified in the function lab (tests/lab/FUN_0051bb40.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0051bb40(void* self, uint32_t entryEax) {
    h2::wr<uint8_t>(self, 0x112E, 0u);
    h2::wr<uint8_t>(self, 0x1174, 0u);
    return entryEax & 0xFFFFFF00u;
}

} // namespace h2::impl
