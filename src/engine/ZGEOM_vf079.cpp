// ZGEOM vtable slot 79 -- 0x0043DCE0 -- walk the children of this->0x10->0x8; for the one equal to `target`, poke it (slot 20 of target), clear a pointer cell and call obj->vf16(this).
//
//   uint32_t __thiscall ZGEOM_vf079(ZGEOM* this, void* target);       // RET 4; EAX = see below
//
// r = 0x005BDBA0(this->0x8);   if (AL(r) == 0) return r;             // the callee's FULL EAX (junk in bits 8..31 is returned as is)
// if (this->0x10->0x8 != 0) {
//     this->0x10->0x8->vf18(&it);                                    // slot 18 (0x48), `it` = the 12-byte local area (sub esp,0xC)
//     h = this->0x10->0x8->vf20(&it);                                // slot 20 (0x50); this->0x10->0x8 is re-read from memory before every call
//     while (it != 0) {                                              // `it` is tested; the handle that is looked up is the call RESULT h
//         obj = 0x0040D7D0(h);                                       // __thiscall, ECX = handle
//         if (obj == target) {
//             if ((obj->0x8 & 4) && (this->0x10->0x4 & 5)) target->vf20(4, 0, 0);          // slot 20 (0x50) of the target itself, 3 arguments
//             if ((obj->0x20 & 8) && obj->0x28 && this->0x10 && this->0x10->0x10) *(uint32_t*)this->0x10->0x10 = 0;
//             obj->vf16(this);                                       // slot 16 (0x40), then leave the loop
//             break;
//         }
//         h = this->0x10->0x8->vf20(&it);
//     }
// }
// r = this->0x10->0x8->vf5();   if (r != 0) return r;                // slot 5 (0x14), no arguments, full EAX tested
// return this->vf77();                                               // slot 77 (0x134), no arguments; its EAX stays in EAX
//
// Verified in the function lab (tests/lab/ZGEOM_vf079.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf079(void* self, void* /*edx*/, void* target) {
    uint32_t frame[3];                                                  // the original's 12-byte local area
    const uint32_t r0 = h2::callThis<uint32_t>(0x005BDBA0, rdp(self, 0x8));
    if (static_cast<uint8_t>(r0) == 0u) return r0;

    if (rdp(rdp(self, 0x10), 0x8) != nullptr) {
        h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 18, frame);
        uint32_t h = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 20, frame);
        while (frame[0] != 0u) {
            void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(
                h2::callThis<uint32_t>(0x0040D7D0, reinterpret_cast<const void*>(static_cast<uintptr_t>(h)))));
            if (obj == target) {
                if ((rd<uint8_t>(obj, 0x8) & 4u) != 0u && (rd<uint8_t>(rdp(self, 0x10), 0x4) & 5u) != 0u) h2::vcall<uint32_t>(target, 20, 4u, 0u, 0u);
                if ((rd<uint8_t>(obj, 0x20) & 8u) != 0u && rd<uint32_t>(obj, 0x28) != 0u) {
                    void* const rec = rdp(self, 0x10);
                    if (rec != nullptr) {
                        void* const cell = rdp(rec, 0x10);
                        if (cell != nullptr) wr<uint32_t>(cell, 0, 0u);
                    }
                }
                h2::vcall<uint32_t>(obj, 16, self);
                break;
            }
            h = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 20, frame);
        }
    }
    const uint32_t r5 = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 5);
    if (r5 != 0u) return r5;
    return h2::vcall<uint32_t>(self, 77);
}

} // namespace h2::impl
