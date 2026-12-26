// ZCONTROL vtable slot 83 -- 0x004BF300 -- per-frame/refresh update: run the base update, collect the flags of the child chain into this->0x74, then re-apply
// the enable/visible state through three virtual calls and hand the accumulated flags (and reset them) to vf180.
//
//   uint32_t __thiscall ZCONTROL_vf083(ZCONTROL* this);                          // plain RET, no stack args; EAX = the result of the LAST virtual call (vf180)
//
// 0x0043E670(this)                        (__thiscall, no stack args; base-class vf083; result ignored)
// node = this->0x54                       (read AFTER that call)
// while (0x004347F0(node) != 0) {         (__thiscall, no stack args; full EAX tested: 0/1)
//     if (AL(0x005BDB40(node, 0x20002C)))     (__thiscall, RET 4; only AL is tested)
//         this->0x74 |= (*(uint32_t*)(*(uint32_t*)(node+0x54) + 0x24));         (node+0x54 and the target dword are read each time, after the call)
//     node = 0x005BB070(node);            (__thiscall, no stack args; returns the next node in EAX)
// }
// this.vf048(  (this->0x6C & 1) ? 0 : 1 )    slot 48  (0xC0/4);  the byte at this+0x6C is read (test byte [esi+0x6c],1) AFTER the loop
// if (this->0x6C & 2) this.vf176() else this.vf175()      slots 176 (0x2C0) / 175 (0x2BC); the byte is read AGAIN (the vf048 call may have changed it)
// a = this->0x70;  this->0x70 = 0;  return this.vf180(a);                         slot 180 (0x2D0): its result is the EAX of the whole function
// The virtual-slot target is read from the vtable at each call. Verified in the function lab (tests/lab/ZCONTROL_vf083.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCONTROL_vf083(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x0043E670, self);
    void* node = rdp(self, 0x54);
    while (h2::callThis<uint32_t>(0x004347F0, node) != 0u) {
        if ((h2::callThis<uint32_t>(0x005BDB40, node, 0x0020002Cu) & 0xFFu) != 0u) {
            const uint32_t v = rd<uint32_t>(rdp(node, 0x54), 0x24);
            wr<uint32_t>(self, 0x74, rd<uint32_t>(self, 0x74) | v);
        }
        node = h2::callThis<void*>(0x005BB070, node);
    }
    if ((rd<uint8_t>(self, 0x6C) & 1u) == 0u) h2::vcall<uint32_t>(self, 48, 1u);
    else                                      h2::vcall<uint32_t>(self, 48, 0u);
    if ((rd<uint8_t>(self, 0x6C) & 2u) == 0u) h2::vcall<uint32_t>(self, 175);
    else                                      h2::vcall<uint32_t>(self, 176);
    const uint32_t a = rd<uint32_t>(self, 0x70);
    wr<uint32_t>(self, 0x70, 0u);
    return h2::vcall<uint32_t>(self, 180, a);
}

} // namespace h2::impl
