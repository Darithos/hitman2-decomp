// FUN_005f2670 -- 0x005F2670 -- byte getter: return the byte at this+0xA278 in AL (slot 0 of the interface vtable at 0x00661D98, data ref only).
//
//   uint32_t __thiscall FUN_005f2670(void* this);      // plain RET, no stack argument; no direct caller (vtable slot only): convention read from the asm (`mov al,[ecx+0xA278]`, ECX is the receiver)
//
//   al = [this+0xA278] ; return al ;
// EAX AT THE RET: only AL is written, so EAX = (caller's EAX & 0xFFFFFF00) | al: `entryEax` (the hook stub passes the caller's EAX in EDX).
// Verified in the function lab (tests/lab/FUN_005f2670.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f2670(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | h2::rd<uint8_t>(self, 0xA278);
}

} // namespace h2::impl
