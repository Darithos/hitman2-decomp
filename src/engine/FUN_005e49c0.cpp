// FUN_005e49c0 -- 0x005E49C0 -- setter: store the low byte of the argument at this+0x18.
//
//   uint32_t __thiscall FUN_005e49c0(void* this, uint32_t v);       // RET 4 (caller FUN_005D5E30 0x005D5E41, EAX unused there)
//
//   [this+0x18] = (uint8_t)v ;
// EAX AT THE RET: only AL is written (`mov al,[esp+4]`), so EAX = (caller's EAX & 0xFFFFFF00) | (v & 0xFF): `entryEax` (the hook stub passes the caller's EAX in EDX).
// Verified in the function lab (tests/lab/FUN_005e49c0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e49c0(void* self, uint32_t entryEax, uint32_t v) {
    const uint8_t al = static_cast<uint8_t>(v);
    h2::wr<uint8_t>(self, 0x18, al);
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
