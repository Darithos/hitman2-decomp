// ZTreeGroup::vf184 -- 0x00457610 -- notify the group's owner (0x005BDA60 of this+8) about `obj`: for a plain member walk its children with this->vf184, for a
// special member hand the node to owner.vf172.
//
//   uint32_t __thiscall ZTreeGroup_vf184(ZTreeGroup* this, ZObj* obj);              // RET 4; returns the EAX the original leaves (see below)
//
// node  = obj->(+0x54);   flags = node ? *(uint32_t*)(*(node+0xC) + 0x23) : 0x200002;           // unaligned dword
// if (!(flags & 0x100000)) return flags;
// owner = 0x005BDA60(this->(+8));                                               // __thiscall on the dword at this+8, no stack args, returns a pointer
// if (owner == 0) return 0;
// if (0x005BDB40(obj, 0x100020) AL != 0) {                                      // __thiscall, RET 4
//     node = obj->(+0x54);                                                      // re-read
//     if (node.vf189() AL != 0) return;                                         // slot 0x2F4
//     return owner.vf172(node);                                                 // slot 0x2B0
// }
// for (c = obj->(+0x54)->(+0x50); 0x00429240(c) != 0; c = c->(+0x60)) this.vf184(c);          // slot 0x2E0 = this very slot; 0x429240 is __thiscall, no stack args
//
// EAX at the RET (audited; every path writes EAX before the RET, so no `entryEax`):
//   flags clear: the flags dword;  owner null: 0;  node.vf189 AL != 0: the FULL vf189 result;  owner.vf172 call: its result;
//   walk: the result of the last 0x00429240 call, which is 0 (the loop ends on zero); the vf184 results are overwritten.
// `AL != 0` tests look at the low byte only; the upper EAX bits (junk from the callee) travel into the returned EAX.
// Verified in the function lab (tests/lab/ZTreeGroup_vf184.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTreeGroup_vf184(void* self, void* /*edx*/, void* obj) {
    void* const node0 = rdp(obj, 0x54);
    const uint32_t flags = (node0 != nullptr) ? rd<uint32_t>(rdp(node0, 0xC), 0x23) : 0x200002u;
    if ((flags & 0x100000u) == 0) return flags;
    void* const owner = h2::callThis<void*>(0x005BDA60, rdp(self, 8));
    if (owner == nullptr) return 0u;
    uint32_t eax = h2::callThis<uint32_t>(0x005BDB40, obj, 0x100020u);
    if ((eax & 0xFFu) != 0) {
        void* const node = rdp(obj, 0x54);
        eax = h2::vcall<uint32_t>(node, 0x2F4 / 4);
        if ((eax & 0xFFu) != 0) return eax;
        return h2::vcall<uint32_t>(owner, 0x2B0 / 4, node);
    }
    void* child = rdp(rdp(obj, 0x54), 0x50);
    eax = h2::callThis<uint32_t>(0x00429240, child);
    while (eax != 0) {
        h2::vcall<uint32_t>(self, 0x2E0 / 4, child);
        child = rdp(child, 0x60);
        eax = h2::callThis<uint32_t>(0x00429240, child);
    }
    return eax;
}

} // namespace h2::impl
