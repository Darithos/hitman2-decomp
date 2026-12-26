// ZIKLNKOBJ vtable slot 203 -- 0x00470740 -- forward three arguments to the helper object at this+0x6C (0x00613740); when it succeeds call this.vf131().
//
//   uint32_t __thiscall ZIKLNKOBJ_vf203(ZIKLNKOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3);    // RET 0xC; AL = success (0/1), bits 8..31 see below
//
// r  = 0x00613740(ECX = this->0x6C, /*first = top*/ this, a1, a2, a3);         // __thiscall, RET 0x10; tested with a FULL `test eax,eax` -> BL = (r != 0)
// if (BL) eax = this.vf131();                                                  // slot 0x20C / 4, ECX = this; EAX at the call is the vtable pointer
// return (eax & 0xFFFFFF00) | BL;                                              // `mov al,bl`
//
// EAX AT THE RET: only AL is written (`mov al,bl`), so bits 8..31 are those of the last call's result: the vf131 result when BL == 1, otherwise r itself (which is 0 then, so 0).
// 0x00613740 returns exactly 0 or 1 on every path (`xor eax,eax` / `mov eax,1`) and never depends on the caller's EAX; the receiver of vf131 is `this`, so the targets are the
// slot-131 methods of ZIKLNKOBJ and its descendants: all of them resolve to 0x0047EC20 (ZLNKOBJ_vf131, which starts by overwriting EAX completely), so the vf131 call needs no EAX preload.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf203.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf203(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint32_t eax = h2::callThis<uint32_t>(0x00613740, rdp(self, 0x6C), static_cast<const void*>(self), a1, a2, a3);
    const uint32_t bl = (eax != 0u) ? 1u : 0u;
    if (bl != 0u) eax = h2::vcall<uint32_t>(self, 131);
    return (eax & 0xFFFFFF00u) | bl;
}

} // namespace h2::impl
