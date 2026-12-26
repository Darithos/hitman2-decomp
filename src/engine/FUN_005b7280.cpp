// FUN_005b7280 -- 0x005B7280 -- is this->field8 >= this->fieldC (signed)?  (e.g. "cursor at end": position at +8, end at +0xC)
//
//   uint32_t __thiscall FUN_005b7280(void* this, uint32_t a1);      // RET 4 (the stack argument is not read); EAX = 0 or 1 in all of EAX (`xor edx,edx ; cmp eax,esi ; setge dl ; mov eax,edx`)
//                                                                   // vtable slot only (0x0065F410), no direct caller
//
//   return (int32_t)[this+8] >= (int32_t)[this+0xC];
//
// Verified in the function lab (tests/lab/FUN_005b7280.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b7280(void* self, void* /*edx*/, uint32_t /*a1*/) {
    const int32_t a = h2::rd<int32_t>(self, 8);
    const int32_t b = h2::rd<int32_t>(self, 0xC);
    return a >= b ? 1u : 0u;
}

} // namespace h2::impl
