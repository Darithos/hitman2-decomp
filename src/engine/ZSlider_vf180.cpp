// ZSlider vtable slot 180 -- 0x004C3750 -- broadcast: run the ZCONTROL base, then walk the child list at this+0x50 and forward the argument to every child that has flag 0x80100032.
//
//   uint32_t __thiscall ZSlider_vf180(ZSlider* this, uint32_t arg);                  // RET 4; EAX = 0 on every path (the loop ends on a zero 0x00429240 result), NOT void
//
// callThis(0x004BF930, this, arg);                         // ZCONTROL_vf180 (__thiscall, RET 4); result ignored
// n = this->0x50;                                          // list node (EDI)
// while (callThis(0x00429240, n) != 0) {                   // __thiscall(ECX = node), no stack args: "node is valid and its flag bit is set" -> 1, else 0 (EAX = 1 or 0)
//     child = n->0x54;                                     // ESI
//     if (AL(child.vf115(0x80100032)) != 0)                // [eax+0x1CC], 1 stack arg; only AL is tested (the vtable is re-read for the next call)
//         child.vf180(arg);                                // [edx+0x2D0], 1 stack arg (EBX = arg, kept across the calls); result ignored
//     n = n->0x60;                                         // next node (read after the calls)
// }
// return 0;                                                // EAX at the RET: the loop condition `test eax,eax` just saw 0 (both exits are `jz`/fall-through after it)
//
// The two loop-exit paths are both reached right after `test eax,eax` with EAX == 0, so the function always returns exactly 0. Verified in the function lab (tests/lab/ZSlider_vf180.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSlider_vf180(void* self, void* /*edx*/, uint32_t arg) {
    h2::callThis<uint32_t>(0x004BF930, self, arg);
    void* node = rdp(self, 0x50);
    while (h2::callThis<uint32_t>(0x00429240, node) != 0u) {
        void* const child = rdp(node, 0x54);
        if ((h2::vcall<uint32_t>(child, 115, 0x80100032u) & 0xFFu) != 0u)
            h2::vcall<uint32_t>(child, 180, arg);
        node = rdp(node, 0x60);
    }
    return 0u;
}

} // namespace h2::impl
