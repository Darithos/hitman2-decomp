// FUN_005b9510 -- 0x005B9510 -- iozip.cpp: free a block of the free-block table (the counterpart of FUN_005b9470): coalesce it with the free records that touch it, or append a new record.
//
//   uint32_t __thiscall FUN_005b9510(void* this, uint32_t userPtr);   // RET 4; second parameter = entryEax (the null-pointer path never writes EAX: returns the CALLER's EAX)
//
//   this[0] = table of (start, length) records, this[4] = capacity, this[8] = count. The block header (its size) is the dword in front of userPtr.
//   if (userPtr == 0) return entryEax;
//   blk = userPtr - 4; size = [blk]; merge = 0; eax = this[0];
//   for (i = 0; count != 0 && i < this[8]; ++i, eax += 8) {                       // loop condition re-reads this[8]
//       if (blk + size == eax.start) { size += eax.len; eax.start = blk; }                        // the record follows the block
//       else if (eax.start + eax.len == blk) { size += eax.len; blk = eax.start; }              // the record precedes the block
//       else continue;
//       eax.len = size;
//       if (merge) {                                                              // second adjacent record: drop the FIRST merged record, moving the last record into its slot
//           n = --this[8]; last = this[0] + n * 8;
//           if (merge == last) return last;
//           *merge = *last; return last.len;
//       }
//       merge = eax;
//   }
//   if (merge) return eax;                                                        // (the loop's final record pointer = table + 8 * count)
//   if (this[8] >= this[4]) return eax;                                           // full
//   eax = this[0] + this[8]++ * 8;  if (eax) { eax.start = blk; eax.len = size; }  return eax;
//
// EAX at every ret is reproduced as the original leaves it (the table walk pointer, the new record, the last record's address or length, or the entry EAX). Convention from the asm: ECX read,
// one stack argument, `ret 4`. The original also uses its own argument slot as the loop counter (unobservable). Verified in the function lab (tests/lab/FUN_005b9510.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
inline void* FUN_005b9510_P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall FUN_005b9510(void* self, uint32_t entryEax, uint32_t userPtr) {
    if (userPtr == 0u) return entryEax;
    const uint32_t n0 = h2::rd<uint32_t>(self, 8);
    uint32_t size = h2::rd<uint32_t>(FUN_005b9510_P(userPtr), static_cast<uintptr_t>(0xFFFFFFFCu));
    uint32_t eax = h2::rd<uint32_t>(self, 0);
    uint32_t blk = userPtr - 4u;
    uint32_t merge = 0u;
    if (n0 != 0u) {
        uint32_t i = 0;
        for (;;) {
            const uint32_t start = h2::rd<uint32_t>(FUN_005b9510_P(eax), 0);
            uint32_t len = h2::rd<uint32_t>(FUN_005b9510_P(eax), 4);
            bool hit = false;
            if (size + blk == start) {
                h2::wr<uint32_t>(FUN_005b9510_P(eax), 0, blk);
                hit = true;
            } else if (len + start == blk) {
                len = h2::rd<uint32_t>(FUN_005b9510_P(eax), 4);
                blk = start;
                hit = true;
            }
            if (hit) {
                size += len;
                h2::wr<uint32_t>(FUN_005b9510_P(eax), 4, size);
                if (merge != 0u) {
                    const uint32_t cnt = h2::rd<uint32_t>(self, 8) - 1u;
                    h2::wr<uint32_t>(self, 8, cnt);
                    const uint32_t last = h2::rd<uint32_t>(self, 0) + cnt * 8u;
                    if (merge == last) return last;
                    const uint32_t a = h2::rd<uint32_t>(FUN_005b9510_P(last), 0);
                    h2::wr<uint32_t>(FUN_005b9510_P(merge), 0, a);
                    const uint32_t l = h2::rd<uint32_t>(FUN_005b9510_P(last), 4);
                    h2::wr<uint32_t>(FUN_005b9510_P(merge), 4, l);
                    return l;
                }
                merge = eax;
            }
            const uint32_t cnt = h2::rd<uint32_t>(self, 8);
            eax += 8u;
            ++i;
            if (!(i < cnt)) break;
        }
        if (merge != 0u) return eax;
    }
    uint32_t used = h2::rd<uint32_t>(self, 8);
    if (used >= h2::rd<uint32_t>(self, 4)) return eax;
    eax = h2::rd<uint32_t>(self, 0) + used * 8u;
    ++used;
    h2::wr<uint32_t>(self, 8, used);
    if (eax != 0u) {
        h2::wr<uint32_t>(FUN_005b9510_P(eax), 0, blk);
        h2::wr<uint32_t>(FUN_005b9510_P(eax), 4, size);
    }
    return eax;
}

} // namespace h2::impl
