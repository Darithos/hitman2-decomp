// ZWINOBJSPRITEHOLDER::vf057 -- 0x005AF1E0 -- store `value` into a slot (obtained from the child object at this+0x24, or from vf001 when there is none) and link a 8-byte node for it
// at the tail of the holder's own singly linked list (this+0x1C = tail, this+0x20 = head).
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf057(ZWINOBJSPRITEHOLDER* this, uint32_t value);       // RET 4; EAX = edi + 4 (a pointer: the address just after the slot)
//
// if (child = this->0x24) {                                   // L = a 12-byte local the callees fill (the original's `sub esp,0xc`; passed by address)
//     child.vf18(&L);                                         // displacement 0x48, 1 argument, result ignored
//     child = this->0x24;  r = child.vf20(&L);                // displacement 0x50
//     if (L[0] != 0) { edi = r + (2 - this->0x18) * 4;  child = this->0x24;  child.vf17(&L); }       // displacement 0x44, result ignored
//     else           { edi = value; }                         // (value is used as a pointer here)
//     *(uint32_t*)edi = value;
//     child = this->0x24;  if (child.vf5() == 0) {            // displacement 0x14, no arguments
//         child = this->0x24;  if (child) child.vf0(1);       // displacement 0 = scalar deleting destructor, flag 1
//         this->0x24 = 0;
//     }
// } else {
//     edi = callThis(0x005ADEC0, this, value) - 4;            // ZWINOBJSPRITEHOLDER_vf001 (__thiscall, RET 4)
// }
// n = edi + this->0x18 * 4 - 8;                               // a node of two dwords {next, prev}; this->0x18 is re-read here
// n[0] = 0;  n[1] = 0;  n[1] = this->0x1C;  n[0] = 0;
// if (this->0x1C != 0) { *(uint32_t*)this->0x1C = n;  this->0x1C = n; }      // tail re-read AFTER the node stores (it may alias them)
// else                 { this->0x20 = n;  this->0x1C = n; }
// return edi + 4;
//
// Every `this->0x24` is re-read just before its call (a callee may change it); the stores keep the original's order. All paths end in `lea eax,[edi+4]`, so EAX is fully defined.
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf057.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf057(void* self, void* /*edx*/, uint32_t value) {
    uint32_t frame[3];                                          // 12 bytes: the original's local region; the callees write through its address
    uint32_t edi;
    if (rd<uint32_t>(self, 0x24) != 0) {
        h2::vcall<uint32_t>(rdp(self, 0x24), 18, frame);
        const uint32_t r = h2::vcall<uint32_t>(rdp(self, 0x24), 20, frame);
        if (rd<uint32_t>(frame, 0) != 0) {
            edi = r + (2u - rd<uint32_t>(self, 0x18)) * 4u;
            h2::vcall<uint32_t>(rdp(self, 0x24), 17, frame);
        } else {
            edi = value;
        }
        wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(edi)), 0, value);
        if (h2::vcall<uint32_t>(rdp(self, 0x24), 5) == 0) {
            void* const child = rdp(self, 0x24);
            if (child != nullptr) h2::vcall<uint32_t>(child, 0, 1u);
            wr<uint32_t>(self, 0x24, 0);
        }
    } else {
        edi = h2::callThis<uint32_t>(0x005ADEC0, self, value) - 4u;
    }
    void* const node = reinterpret_cast<void*>(static_cast<uintptr_t>(edi + rd<uint32_t>(self, 0x18) * 4u - 8u));
    wr<uint32_t>(node, 0, 0);
    wr<uint32_t>(node, 4, 0);
    wr<uint32_t>(node, 4, rd<uint32_t>(self, 0x1C));
    wr<uint32_t>(node, 0, 0);
    const uint32_t nodeAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node));
    void* const tail = rdp(self, 0x1C);
    if (tail != nullptr) {
        wr<uint32_t>(tail, 0, nodeAddr);
        wr<uint32_t>(self, 0x1C, nodeAddr);
        return edi + 4u;
    }
    wr<uint32_t>(self, 0x20, nodeAddr);
    wr<uint32_t>(self, 0x1C, nodeAddr);
    return edi + 4u;
}

} // namespace h2::impl
