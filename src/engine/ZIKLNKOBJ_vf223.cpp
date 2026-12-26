// ZIKLNKOBJ vtable slot 223 -- 0x00470F20 -- if a1 == 0 return vf225(); otherwise, when both vf226() and vf227() are valid (!= -1), (re)start the timer-like sub-object at this+0x1A0.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf223(ZIKLNKOBJ* this, uint32_t a1);        // RET 4; EAX = the result of the LAST call made (or -1), see below
//
// if (a1 == 0) return this.vf225();                                           // slot 0x384 / 4
// r = this.vf226();  if (r == -1) return r;                                   // slot 0x388 / 4, FULL 32-bit compare
// r = this.vf227();  if (r == -1) return r;                                   // slot 0x38C / 4
// sub = this + 0x1A0;
// 0x0046FB50(ECX = sub, /*first = top*/ 0, 0, a1);                            // __thiscall, RET 0xC; result overwritten below
// if ((byte)this[0x105] & 1) {                                                // re-read after the call
//     r = 0x0046FE30(ECX = sub);                                              // __thiscall, no args: EAX = [sub+0x35], AL = (that < 0)
//     if (AL(r) == 0) { *(uint32_t*)(this + 0x105) |= 1; return r; }
// }
// r = 0x0046FBC0(ECX = sub, /*first = top*/ 0.8f (0x3F4CCCCD), 0);            // __thiscall, RET 8
// *(uint32_t*)(this + 0x105) |= 1;  return r;                                 // a 4-byte read-modify-write at an unaligned offset
//
// EAX AT THE RET is always the result of a call: vf225 (a1 == 0), the -1 that vf226 / vf227 returned, 0x0046FE30 (AL == 0) or 0x0046FBC0. All of those write EAX completely before
// they can return, independent of the EAX they are called with: 0x0046FE30 starts with `mov eax,[ecx+0x35]`, 0x0046FBC0 reaches `mov eax,[esp+0xc]` before its first branch (its upper
// bits then come from a `fnstsw ax` / `mov al,..` on the way, all computed by the callee itself), and the `this`-receiver slots 225 / 226 / 227 resolve (for ZIKLNKOBJ and every
// descendant in data/vtables_raw.json) to 0x00471010 / 0x004704C0 / 0x004704D0, whose results are again those of a full-EAX callee. So plain calls reproduce the original's EAX.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf223.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf223(void* self, void* /*edx*/, uint32_t a1) {
    if (a1 == 0u) return h2::vcall<uint32_t>(self, 225);
    uint32_t r = h2::vcall<uint32_t>(self, 226);
    if (r == 0xFFFFFFFFu) return r;
    r = h2::vcall<uint32_t>(self, 227);
    if (r == 0xFFFFFFFFu) return r;
    void* const sub = static_cast<uint8_t*>(self) + 0x1A0;
    h2::callThis<uint32_t>(0x0046FB50, sub, 0u, 0u, a1);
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
