// FUN_005dd410 -- 0x005DD410 -- set flag bit 6 in the byte at this+7 of a script value header.
//
//   uint32_t __thiscall FUN_005dd410(void* this);                // plain RET, no stack argument (callers 0x005DAA50, 0x005DAAAD, 0x005DAB5E: `mov ecx,.. ; call`, EAX unused there)
//
//   [this+7] |= 0x40 ;
// EAX AT THE RET (R1): the function never writes EAX, so the CALLER's EAX comes back unchanged: the second parameter is `entryEax` (the hook stub copies the caller's EAX into EDX) and it is returned.
// Verified in the function lab (tests/lab/FUN_005dd410.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dd410(void* self, uint32_t entryEax) {
    h2::wr<uint8_t>(self, 7, static_cast<uint8_t>(h2::rd<uint8_t>(self, 7) | 0x40u));
    return entryEax;
}

} // namespace h2::impl
