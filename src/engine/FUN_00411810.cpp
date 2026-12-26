// FUN_00411810 -- 0x00411810 -- vtable method (slot 13 of the class with vtable 0x0063BC38): returns the byte at this+0x45 in AL.
//
//   uint8_t __thiscall FUN_00411810(void* this);   // plain RET; AL = this[0x45], EAX bits 8..31 = the CALLER's EAX (`mov al,[ecx+0x45]` only writes AL)
//
// R1 entryEax: EAX = (caller's EAX & 0xFFFFFF00) | byte (the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/FUN_00411810.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00411810(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | h2::rd<uint8_t>(self, 0x45);
}

} // namespace h2::impl
