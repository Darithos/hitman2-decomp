// FUN_004a0dd0 -- 0x004A0DD0 -- recompute a page count: this+0xC = ceil(this+8 / this+0) (this+0 = items per page, this+8 = item count), clamped at 0; with a page size of 0 the page
// count is just the item count.
// Direct callers: FUN_004a0e00 0x004A0E2E (its EAX is returned by that function), FUN_004a0e40 0x004A0E80.
//
//   int __thiscall FUN_004a0dd0(void* this);           // plain RET, no stack argument; EAX = the value stored first (all of EAX on every path)
//
//   s = *(int*)this;                                    // items per page
//   if (s == 0) { v = *(int*)(this+8); *(int*)(this+0xC) = v; return v; }
//   q = (*(int*)(this+8) + s - 1) / s;                  // `lea eax,[edx+esi-1] ; cdq ; idiv esi`, signed, truncating (the sum wraps in 32 bits)
//   *(int*)(this+0xC) = q;
//   if (q < 0) *(int*)(this+0xC) = 0;                   // second store; EAX keeps the negative quotient
//   return q;
// The division traps (#DE) exactly like the original for INT_MIN / -1 (not driven).
// Verified in the function lab (tests/lab/FUN_004a0dd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004a0dd0(void* self, void* /*edx*/) {
    const int32_t s = h2::rd<int32_t>(self, 0);
    if (s == 0) {
        const uint32_t v = h2::rd<uint32_t>(self, 8);
        h2::wr<uint32_t>(self, 0xC, v);
        return v;
    }
    const int32_t sum = static_cast<int32_t>(h2::rd<uint32_t>(self, 8) + static_cast<uint32_t>(s) - 1u);
    const int32_t q = sum / s;
    h2::wr<int32_t>(self, 0xC, q);
    if (q < 0) h2::wr<uint32_t>(self, 0xC, 0u);
    return static_cast<uint32_t>(q);
}

} // namespace h2::impl
