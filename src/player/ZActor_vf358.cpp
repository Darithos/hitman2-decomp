// ZActor vtable slot 358 -- 0x00465FE0 -- take the first occupied slot of the slot array of the object that +0x5AD points to.
//
//   uint32_t __thiscall ZActor_vf358(ZActor* this);                          // RET; returns the EAX the original leaves (callers use it)
//
// EAX at the RET (audited; the second parameter is `entryEax`: the hook stub passes the caller's EAX at entry in EDX for this function):
//   P null, or slots null  -> EAX is never written: the caller's EAX at entry (entryEax);
//   n <= 0                 -> 0;   scan ran out (no occupied slot) -> n (the loop index);   slot i occupied -> i (the index, before it is cleared).
//
// P = this->+0x5AD, slots = P->+0x10 (dword array), n = (int32)P->+0x08, records = P->+0x0C (16-byte records).
// this->+0x5D2 is cleared first. If P, slots are non-null and n > 0 and slots[i] is the first non-zero entry (i < n): this->+0x5D6 =
// records[i].first dword, this->+0x5D2 = slots[i], slots[i] = 0. The original re-reads P->+0x10 after each store; so does this.
//
// Verified in the function lab (tests/lab/ZActor_vf358.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_vf358(void* self, uint32_t entryEax) {
    void* p = rdp(self, 0x5AD);
    wr<uint32_t>(self, 0x5D2, 0);
    if (!p) return entryEax;
    const uint8_t* slots = static_cast<const uint8_t*>(rdp(p, 0x10));
    if (!slots) return entryEax;
    const int32_t n = rd<int32_t>(p, 0x08);
    if (n <= 0) return 0;                                              // XOR EAX,EAX before the test
    int32_t i = 0;
    while (rd<uint32_t>(slots, i * 4) == 0) {
        if (++i >= n) return static_cast<uint32_t>(i);                 // EAX = the loop index = n
    }
    const void* records = rdp(p, 0x0C);
    wr<uint32_t>(self, 0x5D6, rd<uint32_t>(records, static_cast<uintptr_t>(i) * 16));
    wr<uint32_t>(self, 0x5D2, rd<uint32_t>(rdp(p, 0x10), static_cast<uintptr_t>(i) * 4));
    wr<uint32_t>(rdp(p, 0x10), static_cast<uintptr_t>(i) * 4, 0);
    return static_cast<uint32_t>(i);                                   // EAX still holds the index
}

} // namespace h2::impl
