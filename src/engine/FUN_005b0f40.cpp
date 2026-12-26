// FUN_005b0f40 -- 0x005B0F40 -- CCom family slot: forward (a1, 2) to this->vf39 (+0x9C). Vtables 0x0063B2C0 / 0x0063B380 / 0x0065F270 and one direct call at 0x0057FBA9.
//
//   uint32_t __thiscall FUN_005b0f40(void* this, uint32_t a1);     // RET 4
//
//   return this->vf39(a1, 2);                      // `push 2 ; push a1 ; call [eax+0x9C]`: two stack arguments (slot 39 = 0x005B0F60 in all three vtables, RET 8)
//
// EAX AT THE RET: the slot's result, untouched. Slot 39 of every class that holds this function is 0x005B0F60, which writes all of EAX on every path (0 after `test eax,eax`, or an
// lea), so the entry EAX never reaches the result and no preload is needed. The one direct caller (0x0057FBA9) sits outside any recovered function: its receiver is not known.
// Verified in the function lab (tests/lab/FUN_005b0f40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b0f40(void* self, void* /*edx*/, uint32_t a1) {
    return h2::vcall<uint32_t>(self, 39, a1, 2u);
}

} // namespace h2::impl
