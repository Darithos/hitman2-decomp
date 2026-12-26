// FUN_0059b100 -- 0x0059B100 -- (timeslicing.h) store a byte argument at this+4.
//
//   uint32_t __thiscall FUN_0059b100(void* this, uint8_t v);       // RET 4; EAX = (caller's EAX & 0xFFFFFF00) | v
//
//   al = (uint8_t)[esp+4];  [this+4] = al;  return;     // `mov al,[esp+4] ; mov [ecx+4],al ; ret 4`
//
// EAX AT THE RET: only AL is written (`mov al,[esp+4]`), so EAX = (entry EAX & 0xFFFFFF00) | v: `entryEax` (the hook stub passes the caller's EAX in EDX), as in FUN_0040ad70.
// Verified in the function lab (tests/lab/FUN_0059b100.cpp; EaxThunk), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::wr;

uint32_t __fastcall FUN_0059b100(void* self, uint32_t entryEax, uint32_t v) {
    const uint8_t al = static_cast<uint8_t>(v);
    wr<uint8_t>(self, 0x4, al);
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
