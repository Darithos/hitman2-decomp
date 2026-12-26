// FUN_005b9470 -- 0x005B9470 -- iozip.cpp: best-fit allocation from a free-block table (records of 8 bytes: start address, length; count at this+8, table pointer this[0]).
//
//   uint32_t __thiscall FUN_005b9470(void* this, uint32_t size);     // RET 4; EAX = the start address of the block + 4 (header dword in front), or 0, a full dword on every path
//
//   if (size == 0) return 0;
//   n = this[8]; rec = this[0]; need = (size + 7) & ~3;               // 4-byte header + rounding
//   best = 0; bestDiff = 0xFFFFFFFF;
//   for (i = 0; i < n; ++i, ++rec) {                                   // (a count of 0 returns 0 before the loop)
//       if (need <= rec.len && rec.len - need < bestDiff) { best = rec; bestDiff = rec.len - need; if (bestDiff < 8) break; }   // unsigned compares
//   }
//   if (!best) return 0;
//   if (bestDiff < 8) need += bestDiff;                                // a remainder under 8 bytes goes with the block
//   start = best.start;  *start = need;  best.start = start + need;  best.len -= need;
//   if (best.len == 0) { n = --this[8]; last = this[0] + n * 8; if (best != last) *best = *last; }   // drop the empty record, move the last one into its place
//   return start + 4;
//
// Convention from the asm: ECX read (`[ecx+8]`), one stack argument, `ret 4`. Verified in the function lab (tests/lab/FUN_005b9470.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b9470(void* self, void* /*edx*/, uint32_t size) {
    if (size == 0u) return 0u;
    const uint32_t n = h2::rd<uint32_t>(self, 8);
    uint32_t rec = h2::rd<uint32_t>(self, 0);
    uint32_t need = (size + 7u) & 0xFFFFFFFCu;
    uint32_t best = 0u;
    uint32_t bestDiff = 0xFFFFFFFFu;
    if (n == 0u) return 0u;
    for (uint32_t i = 0; i < n; ++i, rec += 8u) {
        const uint32_t len = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(rec)), 4);
        if (need > len) continue;
        const uint32_t diff = len - need;
        if (diff >= bestDiff) continue;
        best = rec;
        bestDiff = diff;
        if (diff < 8u) break;
    }
    if (best == 0u) return 0u;
    void* const b = reinterpret_cast<void*>(static_cast<uintptr_t>(best));
    if (bestDiff < 8u) need += bestDiff;
    const uint32_t start = h2::rd<uint32_t>(b, 0);
    h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(start)), 0, need);
    const uint32_t s2 = h2::rd<uint32_t>(b, 0);
    const uint32_t l2 = h2::rd<uint32_t>(b, 4);
    h2::wr<uint32_t>(b, 0, s2 + need);
    const uint32_t l3 = l2 - need;
    h2::wr<uint32_t>(b, 4, l3);
    if (l3 == 0u) {
        const uint32_t cnt = h2::rd<uint32_t>(self, 8) - 1u;
        h2::wr<uint32_t>(self, 8, cnt);
        const uint32_t tab = h2::rd<uint32_t>(self, 0);
        const uint32_t last = tab + cnt * 8u;
        if (best != last) {
            void* const lp = reinterpret_cast<void*>(static_cast<uintptr_t>(last));
            const uint32_t a = h2::rd<uint32_t>(lp, 0);
            h2::wr<uint32_t>(b, 0, a);
            const uint32_t l = h2::rd<uint32_t>(lp, 4);
            h2::wr<uint32_t>(b, 4, l);
        }
    }
    return start + 4u;
}

} // namespace h2::impl
