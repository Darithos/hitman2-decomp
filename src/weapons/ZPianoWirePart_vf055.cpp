// ZPianoWirePart vtable slot 55 -- 0x00505780 -- when the second argument is non-zero and the flag byte at +0x18 is set, tail-jump to 0x0043D1D0 (ZGEOM_vf055); otherwise return that argument.
//
//   uint32_t __thiscall ZPianoWirePart_vf055(ZPianoWirePart* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10 (own `ret 0x10` / the jump target's RET 0x10)
//
//   if (a2 == 0 || *(uint8_t*)(this+0x18) == 0) return a2;     // EAX = a2 (`mov eax,[esp+8]` is the last write to EAX before the early `ret 0x10`; 0 when a2 == 0)
//   return 0x0043D1D0(this, a1, a2, a3, a4);                    // tail call, four stack arguments
//
// EAX AT THE RET: early exit: a2. Tail path: 0x0043D1D0 starts with `mov eax,[esp+0x10]`, i.e. it never returns the caller's EAX (its result is the result of its own call to 0x005BDE10), so a plain
// call is exact.
// Verified in the function lab (tests/lab/ZPianoWirePart_vf055.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPianoWirePart_vf055(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    if (a2 == 0) return a2;
    if (rd<uint8_t>(self, 0x18) == 0) return a2;
    return h2::callThis<uint32_t>(0x0043D1D0, self, a1, a2, a3, a4);
}

} // namespace h2::impl
