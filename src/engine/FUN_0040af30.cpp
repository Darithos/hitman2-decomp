// FUN_0040af30 -- 0x0040AF30 -- byte setter: this->0x14 = (uint8_t)arg.
//
//   uint32_t __thiscall FUN_0040af30(void* this, uint32_t arg);     // RET 4; referenced only from a vtable (data ref 0x0063B848)
//
//   al = (uint8_t)arg ; [this+0x14] = al ; return ;
// EAX AT THE RET: only AL is written (`mov al,[esp+4]`), so EAX = (caller's EAX & 0xFFFFFF00) | (arg & 0xFF): `entryEax` (the hook stub passes the caller's EAX in EDX).
// Verified in the function lab (tests/lab/FUN_0040af30.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040af30(void* self, uint32_t entryEax, uint32_t arg) {
    const uint8_t al = static_cast<uint8_t>(arg);
    h2::wr<uint8_t>(self, 0x14, al);
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
