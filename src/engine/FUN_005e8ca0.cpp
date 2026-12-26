// FUN_005e8ca0 -- 0x005E8CA0 -- SDL engine: `return [this+0x94] + a` (a pointer into the segment's data block at an offset).
//
//   uint32_t __thiscall FUN_005e8ca0(void* this, uint32_t a);      // RET 4; callers FUN_005e8620 / FUN_005e86c0 / fromDisk (`push x ; mov ecx,.. ; call`)
//
// EAX at the RET: the sum, all of EAX. Verified in the function lab (tests/lab/FUN_005e8ca0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e8ca0(void* self, void* /*edx*/, uint32_t a) {
    return h2::rd<uint32_t>(self, 0x94) + a;
}

} // namespace h2::impl
