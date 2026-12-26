// FUN_00425850 -- 0x00425850 -- eventlist.cpp: compact the pointer array (this+4, count this+0x10) in place, keeping only the entries that are still "live", clearing a flag on the others.
//
//   uint32_t __thiscall FUN_00425850(void* this);   // plain RET, no stack argument; ECX read; EAX = the loop index at exit (= the count it ran over, 0 for an empty list)
//
//   for (rd = wr = [this+4], i = 0; count != 0 && ...; ++i) {                       // do/while: runs only when the initial count != 0; exits when ++i == [this+0x10] (re-read each round)
//       e = *rd++ ; o = 0x0040D7D0(e) ;                                             // __thiscall, plain RET, result = an object or 0
//       if (o != 0 && ( [o+0x24].b & 0x10  ||  !([o+0x66] & 0x10) )) *wr++ = e;      // kept
//       else if (o != 0) [o+0x66] &= ~0x10;                                         // dropped, flag cleared (o == 0: just dropped)
//   }
//   [this+0x10] = (wr - [this+4]) >> 2   (arithmetic shift of the byte difference; [this+4] re-read)
//
// The original begins its loop with `nop ; lea esp,[esp]` (alignment filler inside the size: pad 0042586B(1 byte, skipped) and 0042586C(4 bytes, skipped)).
// Verified in the function lab (tests/lab/FUN_00425850.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00425850(void* self, void* /*edx*/) {
    uint32_t idx = 0;
    const uint32_t base = h2::rd<uint32_t>(self, 4);
    uint32_t wp = base;
    if (h2::rd<uint32_t>(self, 0x10) != 0u) {
        uint32_t rp = base;
        do {
            const uint32_t e = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(rp)), 0);
            rp += 4;
            void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x0040D7D0, reinterpret_cast<void*>(static_cast<uintptr_t>(e)))));
            if (o != nullptr) {
                bool keep = true;
                if ((h2::rd<uint8_t>(o, 0x24) & 0x10u) == 0) {
                    const uint32_t f = h2::rd<uint32_t>(o, 0x66);
                    if ((f & 0x10u) != 0) {
                        h2::wr<uint32_t>(o, 0x66, f & 0xFFFFFFEFu);
                        keep = false;
                    }
                }
                if (keep) {
                    h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(wp)), 0, e);
                    wp += 4;
                }
            }
            ++idx;
        } while (idx != h2::rd<uint32_t>(self, 0x10));
    }
    h2::wr<uint32_t>(self, 0x10, static_cast<uint32_t>(static_cast<int32_t>(wp - h2::rd<uint32_t>(self, 4)) >> 2));
    return idx;
}

} // namespace h2::impl
