// ZConditionList_vf149 -- 0x0046DD70 -- store the low byte of the stack argument into the byte at this+0x39.
//
//   uint32_t __thiscall ZConditionList_vf149(ZConditionList* this, uint32_t value);   // RET 4; only AL = (uint8_t)value is written (mov al,[esp+4])
//
// EAX bits 8..31 are the CALLER's EAX on entry (`entryEax`), AL = low byte of the argument.
// Verified in the function lab (tests/lab/ZConditionList_vf149.cpp), full 32-bit EAX and the written memory compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZConditionList_vf149(void* self, uint32_t entryEax, uint32_t a0) {
    const uint8_t b = (uint8_t)a0;
    h2::wr<uint8_t>(self, 0x39, b);
    return (entryEax & 0xFFFFFF00u) | b;
}

} // namespace h2::impl
