// FUN_0051b2c0 -- 0x0051B2C0 -- ZHITMAN2 state reset (single caller 0x00527868 in FUN_005277D0): clear bit 17 of the flags dword at +0x440, clear the byte at +0x1174, set the byte at +0x1167.
//
//   uint32_t __thiscall FUN_0051b2c0(void* this);        // plain RET, no stack argument (caller: `mov ecx,esi ; call`); EAX = the CALLER's EAX, untouched
//
//   this->0x440 &= 0xFFFDFFFF ;  this->0x1174 = 0 ;  this->0x1167 = 1 ;
//
// EAX AT THE RET: never written (only read-modify-write stores through ECX), so the function returns the caller's EAX unchanged: `uint32_t entryEax` (the hook stub copies the caller's EAX
// into EDX), returned as is.
// Verified in the function lab (tests/lab/FUN_0051b2c0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0051b2c0(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x440, h2::rd<uint32_t>(self, 0x440) & 0xFFFDFFFFu);
    h2::wr<uint8_t>(self, 0x1174, 0u);
    h2::wr<uint8_t>(self, 0x1167, 1u);
    return entryEax;
}

} // namespace h2::impl
