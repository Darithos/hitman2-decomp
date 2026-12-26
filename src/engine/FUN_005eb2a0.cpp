// FUN_005eb2a0 -- 0x005EB2A0 -- call virtual slot 136 for every index 0 .. count-1, count = this->0x4B70 (re-read after every call).
//
//   uint32_t __thiscall FUN_005eb2a0(void* this);                   // plain RET, no stack argument; vtable data reference only (0x00661648, slot 146 of the class at 0x00661400)
//
//   n = this->0x4B70 ; if (n == 0) return 0 ; if ((int)n <= 0) return n ;
//   i = 0 ; do { this.vf136(i) ; n = this->0x4B70 ; ++i ; } while (i < (int)n) ;      // signed compare; vtable re-read for each call; slot target for this class: 0x005EC3F0 (RET 4)
//   return n ;
// EAX AT THE RET: the last count read (`mov eax,[esi+0x4B70]` after each call, or the first read when the loop is skipped): the vf136 results never reach EAX (they are overwritten by the
// re-read), so no preload thunk is needed; EAX is written on every path, so no entryEax.
// Verified in the function lab (tests/lab/FUN_005eb2a0.cpp): the slot mock sometimes rewrites the count, so the re-read is exercised. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005eb2a0(void* self, void* /*edx*/) {
    uint32_t n = h2::rd<uint32_t>(self, 0x4B70);
    if (n == 0u) return n;
    if (static_cast<int32_t>(n) <= 0) return n;
    uint32_t i = 0;
    do {
        h2::vcall<uint32_t>(self, 136, i);
        n = h2::rd<uint32_t>(self, 0x4B70);
        ++i;
    } while (static_cast<int32_t>(i) < static_cast<int32_t>(n));
    return n;
}

} // namespace h2::impl
