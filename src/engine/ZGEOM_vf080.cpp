// ZGEOM vtable slot 80 -- 0x0043DC20 -- walk the children of this->0x10->0x8; for the one equal to `target`, clear a pointer cell and let the container drop it (slot 17).
//
//   uint32_t __thiscall ZGEOM_vf080(ZGEOM* this, void* target);       // RET 4; EAX = see below
//
// r = 0x005BDBA0(this->0x8);   if (AL(r) == 0) return r;             // the callee's FULL EAX (junk in bits 8..31 is returned as is)
// Z = this->0x10->0x8;  Z->vf18(&it);                                // slot 18 (0x48), `it` = the 12-byte local area (sub esp,0xC)
// h = this->0x10->0x8->vf20(&it);                                    // slot 20 (0x50); this->0x10->0x8 is re-read from memory before every call
// while (it != 0) {                                                  // `it` is tested; the handle that is looked up is the call RESULT h
//     obj = 0x0040D7D0(h);                                           // __thiscall, ECX = handle
//     if (obj == target) {
//         if ((obj->0x20 & 8) && obj->0x28 && this->0x10 && this->0x10->0x10) *(uint32_t*)this->0x10->0x10 = 0;
//         this->0x10->0x8->vf17(&it);                                // slot 17 (0x44)
//     }
//     h = this->0x10->0x8->vf20(&it);
// }
// r = this->0x10->0x8->vf5();   if (r != 0) return r;                // slot 5 (0x14), no arguments, full EAX tested
// return this->vf77();                                               // slot 77 (0x134), no arguments; its EAX stays in EAX
//
// Verified in the function lab (tests/lab/ZGEOM_vf080.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf080(void* self, void* /*edx*/, void* target) {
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
                if ((rd<uint8_t>(obj, 0x20) & 8u) != 0u && rd<uint32_t>(obj, 0x28) != 0u) {
                    void* const rec = rdp(self, 0x10);
                    if (rec != nullptr) {
                        void* const cell = rdp(rec, 0x10);
                        if (cell != nullptr) wr<uint32_t>(cell, 0, 0u);
                    }
                }
                h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 17, frame);
            }
            h = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 20, frame);
        }
    }
    const uint32_t r5 = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 5);
    if (r5 != 0u) return r5;
    return h2::vcall<uint32_t>(self, 77);
}

} // namespace h2::impl
