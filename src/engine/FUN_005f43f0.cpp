// FUN_005f43f0 -- 0x005F43F0 -- getter: return the byte at this+0xA273 in AL.
//
//   uint32_t __thiscall FUN_005f43f0(void* this);                   // plain RET, no stack argument; only AL is written
//
//   al = [this+0xA273] ; return (entryEax & 0xFFFFFF00) | al ;
// EAX AT THE RET: `mov al,[ecx+0xa273]` writes only AL, so EAX = (the caller's EAX & 0xFFFFFF00) | al: `entryEax` (the hook stub passes the caller's EAX in EDX).
// No direct caller: referenced only from the vtable cell 0x00661F18 (vtable slot, thiscall by convention: ECX is read before it is written).
// Verified in the function lab (tests/lab/FUN_005f43f0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f43f0(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | h2::rd<uint8_t>(self, 0xA273);
}

} // namespace h2::impl
