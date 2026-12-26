// ZTreeGroup::vf181 -- 0x00457440 -- visit `obj` (a tree member): when its node object has the 0x100000 class flag, run this->vf181 on the node's children, then
// do a trailing action for `obj` itself unless it is the group's own member (this+8).
//
//   uint32_t __thiscall ZTreeGroup_vf181(ZTreeGroup* this, ZObj* obj);              // RET 4; returns the EAX the original leaves (see below)
//
// node  = obj->(+0x54);   flags = node ? *(uint32_t*)(*(node+0xC) + 0x23) : 0x200002;           // unaligned dword
// if (flags & 0x100000) {
//     if (0x005BDB40(obj, 0x100020) AL != 0) {                                  // __thiscall, RET 4
//         if (node.vf189() AL != 0) return;                                     // slot 0x2F4
//         if (node.vf188() AL != 0 && obj != this->(+8)) return;                // slot 0x2F0
//     }
//     for (c = node->(+0x50); c; c = c->(+0x60)) this.vf181(c);                 // slot 0x2D4 = this very slot
// }
// if (obj == this->(+8)) return;
// f = obj->(+0x3C);  if ((f & 0x400) == 0 && (f & 0x40000) != 0) 0x005BE010(obj);          // __thiscall, no stack args
//
// EAX at the RET (audited; every path writes EAX before the RET, so no `entryEax`): it is a running "last value" of the original:
//   flags  ->  0x005BDB40 result  ->  vf189 result  ->  vf188 result  ->  result of the last this.vf181(c) call (full EAX each time),
//   then at the trailing part: obj->(+0x3C) (loaded into EAX), and the result of 0x005BE010 when that is called.
// `AL != 0` tests look at the low byte only; the upper EAX bits (junk from the callee) travel into the returned EAX.
// Verified in the function lab (tests/lab/ZTreeGroup_vf181.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTreeGroup_vf181(void* self, void* /*edx*/, void* obj) {
    void* node = rdp(obj, 0x54);
    uint32_t eax = (node != nullptr) ? rd<uint32_t>(rdp(node, 0xC), 0x23) : 0x200002u;
    if (eax & 0x100000u) {
        eax = h2::callThis<uint32_t>(0x005BDB40, obj, 0x100020u);
        if ((eax & 0xFFu) != 0) {
            eax = h2::vcall<uint32_t>(node, 0x2F4 / 4);
            if ((eax & 0xFFu) != 0) return eax;
            eax = h2::vcall<uint32_t>(node, 0x2F0 / 4);
            if ((eax & 0xFFu) != 0 && obj != rdp(self, 8)) return eax;
        }
        void* child = rdp(node, 0x50);
        while (child != nullptr) {
            eax = h2::vcall<uint32_t>(self, 0x2D4 / 4, child);
            child = rdp(child, 0x60);
        }
    }
    if (obj == rdp(self, 8)) return eax;
    eax = rd<uint32_t>(obj, 0x3C);
    if ((eax & 0x400u) != 0) return eax;
    if ((eax & 0x40000u) == 0) return eax;
    return h2::callThis<uint32_t>(0x005BE010, obj);
}

} // namespace h2::impl
