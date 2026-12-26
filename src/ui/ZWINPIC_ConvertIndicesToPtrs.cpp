// ZWINPIC_ConvertIndicesToPtrs -- 0x004C46A0 -- (zwinpic.cpp; caller CopyDataBlock 0x004C466A) turn a table of {x, index} 8-byte records into {x, pointer} records:
// for i in [0, this->0x38): rec = this->0x40 + 8*i ; rec[+4] = this->0x30 + 0x28 * rec[+4]. Returns the loop counter.
//
//   uint32_t __thiscall ZWINPIC_ConvertIndicesToPtrs(void* this);     // plain RET, no stack argument
//
//   eax = 0 ; if ([this+0x38] == 0) return 0;                          // `jbe` (unsigned <= 0)
//   do { p = [this+0x40] + eax*8 + 4 ; idx = [p] ; base = [this+0x30] ; [p] = base + idx*40 ; n = [this+0x38] ; eax++ } while (eax < n);    // unsigned compare
//   return eax;                                                         // = the count n (EAX = 0 when the table is empty)
//
// Every field is RE-READ on each iteration, in the original's order ([this+0x40], the index, [this+0x30], the store, then [this+0x38]): a record that overlaps `this` changes what
// the next iteration sees. ESI/EDI are saved and restored by the original (push/pop), the compiler does the same for the reimplementation.
// Verified in the function lab (tests/lab/ZWINPIC_ConvertIndicesToPtrs.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZWINPIC_ConvertIndicesToPtrs(void* self, void* /*edx*/) {
    uint32_t i = 0;
    if (h2::rd<uint32_t>(self, 0x38) == 0u) return 0u;
    uint32_t n;
    do {
        const uint32_t table = h2::rd<uint32_t>(self, 0x40);
        const uint32_t idx = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(table)), 8u * i + 4u);
        const uint32_t base = h2::rd<uint32_t>(self, 0x30);
        h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(table)), 8u * i + 4u, base + idx * 40u);
        n = h2::rd<uint32_t>(self, 0x38);
        ++i;
    } while (i < n);
    return i;
}

} // namespace h2::impl
