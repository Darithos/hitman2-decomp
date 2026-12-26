// ZMoveOnSpline vtable slot 85 -- 0x00592970 -- (re)start handler: no-op call, ask the spline helper at this->0x5c, and if it says yes run four virtual hooks and tail-call 0x00592F50.
//
//   uint32_t __thiscall ZMoveOnSpline_vf085(ZMoveOnSpline* this);   // plain RET, no stack arguments
//
//   0x00404C80()                       (a bare `ret`; ECX = this at the call; result ignored)
//   r = 0x005971F0(this->0x5c)         (__thiscall, `mov eax,[ecx+0x4f]; test eax,eax; setnz al`)
//   if (AL(r) == 0) return r;          (the `jz 0x005929BC; pop esi; ret`: EAX is the callee's EAX in full, bits 8..31 = bits 8..31 of the dword at helper+0x4F)
//   0x00597200(this->0x5c)             (__thiscall, result ignored; the field is read AGAIN after the first call)
//   this->vf178(); this->vf196(); this->vf188(); this->vf198();   (see below; results ignored)
//   return 0x00592F50(this)            (TAIL CALL `mov ecx,esi; pop esi; jmp 0x00592F50`; plain RET)
//
// Virtual calls (slot = displacement/4, ECX = this, no stack arguments, results ignored): [vt+0x2C8] = slot 178, [vt+0x310] = slot 196, [vt+0x2F0] = slot 188, [vt+0x318] = slot 198;
// the vtable pointer is re-read before every call.
//
// EAX AT THE RETS: path 1: the full EAX of 0x005971F0 (it writes `mov eax,[..]` first, then only AL by setnz). Path 2: the EAX of 0x00592F50, which starts with `mov eax,[esi+0x103]`, so
// the EAX left by the last virtual call (and the bare-ret 0x00404C80 whose result is also ignored) never reaches the caller: no entryEax needed.
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf085.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMoveOnSpline_vf085(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00404C80, self);
    const uint32_t r = h2::callThis<uint32_t>(0x005971F0, rdp(self, 0x5c));
    if ((r & 0xFFu) == 0) return r;
    h2::callThis<uint32_t>(0x00597200, rdp(self, 0x5c));
    h2::vcall<uint32_t>(self, 0x2c8 / 4);
    h2::vcall<uint32_t>(self, 0x310 / 4);
    h2::vcall<uint32_t>(self, 0x2f0 / 4);
    h2::vcall<uint32_t>(self, 0x318 / 4);
    return h2::callThis<uint32_t>(0x00592F50, self);
}

} // namespace h2::impl
