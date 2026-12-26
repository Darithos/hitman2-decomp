// FUN_005b78f0 -- 0x005B78F0 -- byte getter: return the byte at this+6 in AL.
//
//   uint32_t __thiscall FUN_005b78f0(void* this);                   // plain RET, no stack argument (`mov al,[ecx+6] ; ret`); vtable slot only (0x0065F540), no direct caller
//
// EAX AT THE RET: only AL is written, so EAX = (caller's EAX & 0xFFFFFF00) | al: `entryEax` (the hook stub passes the caller's EAX in EDX).
// Verified in the function lab (tests/lab/FUN_005b78f0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b78f0(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | h2::rd<uint8_t>(self, 6);
}

} // namespace h2::impl
