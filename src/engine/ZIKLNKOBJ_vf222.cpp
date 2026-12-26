// ZIKLNKOBJ vtable slot 222 -- 0x00470FA0 -- like vf223 without the a1 == 0 shortcut: when both vf226() and vf227() are valid (!= -1), (re)start the sub-object at this+0x1A0.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf222(ZIKLNKOBJ* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = the result of the LAST call made (or -1), see below
//
// r = this.vf226();  if (r == -1) return r;                                   // slot 0x388 / 4, FULL 32-bit compare
// r = this.vf227();  if (r == -1) return r;                                   // slot 0x38C / 4
// sub = this + 0x1A0;
// 0x0046FB50(ECX = sub, /*first = top*/ a1, a2, 0);                           // __thiscall, RET 0xC; result overwritten below
// if (this[0x105] & 1) {                                                      // byte test, re-read after the call
//     r = 0x0046FE30(ECX = sub);                                              // __thiscall, no args: EAX = [sub+0x35], AL = (that < 0)
//     if (AL(r) == 0) { *(uint32_t*)(this + 0x105) |= 1; return r; }
// }
// r = 0x0046FBC0(ECX = sub, /*first = top*/ 0.8f (0x3F4CCCCD), 0);            // __thiscall, RET 8
// *(uint32_t*)(this + 0x105) |= 1;  return r;                                 // a 4-byte read-modify-write at an unaligned offset
//
// EAX AT THE RET is always the result of a call (the -1 of vf226 / vf227, 0x0046FE30 with AL == 0, or 0x0046FBC0) and every one of those callees writes EAX completely before it
// can return, whatever EAX it was called with (see ZIKLNKOBJ_vf223.cpp): 0x0046FE30 starts with `mov eax,[ecx+0x35]`, 0x0046FBC0 reaches `mov eax,[esp+0xc]` before its first
// branch, and the `this`-receiver slots 226 / 227 resolve (ZIKLNKOBJ and every descendant) to 0x004704C0 / 0x004704D0. Plain calls reproduce the original's EAX.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf222.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf222(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    uint32_t r = h2::vcall<uint32_t>(self, 226);
    if (r == 0xFFFFFFFFu) return r;
    r = h2::vcall<uint32_t>(self, 227);
    if (r == 0xFFFFFFFFu) return r;
    void* const sub = static_cast<uint8_t*>(self) + 0x1A0;
    h2::callThis<uint32_t>(0x0046FB50, sub, a1, a2, 0u);
    if ((rd<uint8_t>(self, 0x105) & 1u) != 0u) {
        r = h2::callThis<uint32_t>(0x0046FE30, sub);
        if ((r & 0xFFu) == 0u) {
            wr<uint32_t>(self, 0x105, rd<uint32_t>(self, 0x105) | 1u);
            return r;
        }
    }
    r = h2::callThis<uint32_t>(0x0046FBC0, sub, 0x3F4CCCCDu, 0u);
    wr<uint32_t>(self, 0x105, rd<uint32_t>(self, 0x105) | 1u);
    return r;
}

} // namespace h2::impl
