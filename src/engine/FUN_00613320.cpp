// FUN_00613320 -- 0x00613320 -- (zbonemodifybase.cpp) ragdoll entry pointer -> 1-based entry number: 0 for null, -1 for the "current" entry at this->0x24, else (entry - this->0x20) / 479 + 1.
//
//   int __thiscall FUN_00613320(void* this, uint32_t entry);     // RET 4; EAX = the number (all of EAX written on every path)
//
//   if (entry == 0) return 0 ;                         // EAX = entry (= 0)
//   if (entry == [this+0x24]) return 0xFFFFFFFF ;      // `or eax,-1`
//   q = (int32)(((int64)0x4468C067 * (int32)(entry - [this+0x20])) >> 32) >> 7 ;   // one-operand IMUL, SAR 7
//   return q + ((uint32)q >> 31) + 1 ;                 // `lea eax,[edx+eax+1]`
// Entries are 0x1DF bytes apart, so the quotient is the entry index; the inverse is FUN_00613360.
// Verified in the function lab (tests/lab/FUN_00613320.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00613320(void* self, void* /*edx*/, uint32_t entry) {
    if (entry == 0) return 0u;
    if (entry == h2::rd<uint32_t>(self, 0x24)) return 0xFFFFFFFFu;
    const int32_t diff = static_cast<int32_t>(entry - h2::rd<uint32_t>(self, 0x20));
    const int32_t hi = static_cast<int32_t>((static_cast<int64_t>(0x4468C067) * static_cast<int64_t>(diff)) >> 32);
    const int32_t q = hi >> 7;
    return static_cast<uint32_t>(q) + (static_cast<uint32_t>(q) >> 31) + 1u;
}

} // namespace h2::impl
