// FUN_00596a20 -- 0x00596A20 -- (vehicle.cpp) store three float constants at the (unaligned) offsets this+0x29, +0x2D, +0x31: 300.0f, -500.0f, -4.0f.
//
//   uint32_t __thiscall FUN_00596a20(void* this);        // plain RET, no stack argument; EAX = the CALLER's EAX (never written)
//
//   [this+0x29] = 0x43960000 (300.0f);  [this+0x2D] = 0xC3FA0000 (-500.0f);  [this+0x31] = 0xC0800000 (-4.0f);
//
// EAX AT THE RET (ENTRY-EAX): the function never writes EAX, so the original returns the CALLER's EAX unchanged: second parameter `entryEax` (the hook stub copies the caller's EAX into EDX).
// The three stores happen in this order (offsets 0x29, 0x2D, 0x31: adjacent unaligned dwords). Caller: 0x005968C0 (result unused).
// Verified in the function lab (tests/lab/FUN_00596a20.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00596a20(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x29, 0x43960000u);
    h2::wr<uint32_t>(self, 0x2D, 0xC3FA0000u);
    h2::wr<uint32_t>(self, 0x31, 0xC0800000u);
    return entryEax;
}

} // namespace h2::impl
