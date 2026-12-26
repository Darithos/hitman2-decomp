// ZWaypointBeacon vtable slot 87 -- 0x0050FF70 -- compare a word argument with a field, then either a call or a tail call.
//
//   uint32_t __thiscall ZWaypointBeacon_vf087(ZWaypointBeacon* this, uint32_t a1, uint32_t a2);        // RET 8
//
//   if ((uint16_t)a1 == *(uint16_t*)(this+0x18)) { callThis(0x0050FF90, this); return 0; }      // `cmp ax,[ecx+0x18]`: only the LOW WORD of a1 is compared; EAX = 0 (xor eax,eax)
//   return callStd(0x0043E7D0, a1, a2);                                                         // `mov [esp+4],eax` re-stores a1 unchanged; `jmp 0x0043E7D0` (__stdcall, RET 8, no `this`)
//
// EAX: 0 on the equal path, else the tail callee's EAX. Callee-EAX: 0x0043E7D0 starts `mov eax,[esp+8]` and ends `xor eax,eax` (writes EAX before any read), so the entry EAX
// does not matter; 0x0050FF90 is a plain call whose result is overwritten by `xor eax,eax`.
// Verified in the function lab (tests/lab/ZWaypointBeacon_vf087.cpp). Not hooked into the game.
// 2026-11-18: 0x0043E7D0 is __thiscall. The original leaves ECX = this for it (untouched at the tail jump) and the callee uses it (0x0043E7D0 hands ECX on to 0x0043E820, which reads [ecx+0x10];
// 0x004704A0 hands it on to 0x0047C440). Read before as __stdcall without a receiver, with a mock that never looked at ECX (tools/audit_this_calls.py). Comments below that say
// `__stdcall` / `no ECX` for this callee are the old reading.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWaypointBeacon_vf087(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    if (static_cast<uint16_t>(a1) == rd<uint16_t>(self, 0x18)) {
        h2::callThis<uint32_t>(0x0050FF90, self);
        return 0u;
    }
    return h2::callThis<uint32_t>(0x0043E7D0, self, a1, a2);
}

} // namespace h2::impl
