// ZGEOM vtable slot 64 -- 0x0043D980 -- walk the children of the object at this->0x10->0x8; the first one that has flag bit 3 and a [+0x28] value gets its [+0x14] set to `a`.
//
//   uint32_t __thiscall ZGEOM_vf064(ZGEOM* this, uint32_t a);        // RET 4; EAX = the found object (pointer), else the result of 0x005B28D0 (last call)
//
// if (0x005BDBA0(this->0x8) has AL != 0 && (Z = this->0x10->0x8) != 0) {
//     Z->vf18(&it);                                                  // slot 18 (0x48): begin; `it` is the first dword of a 0x8C-byte frame
//     h = this->0x10->0x8->vf20(&it);                                // slot 20 (0x50): next; this->0x10->0x8 is re-read from memory before every call
//     while (it != 0) {                                              // `it` itself is tested, the handle to look up is the call RESULT h
//         obj = 0x0040D7D0(h);                                       // __thiscall, ECX = handle, EAX = object or 0
//         if (obj != 0 && obj->0x28 != 0 && (obj->0x20 & 8) != 0) { obj->0x14 = a; return obj; }
//         h = this->0x10->0x8->vf20(&it);
//     }
// }
// this->vf113(&frame[0xC], 1);                                       // slot 113 (0x1C4): the real callee may write the 0x80 bytes frame+0xC..frame+0x8C
// return 0x005B28D0(&frame[0xC]);                                    // __thiscall, no stack args; its EAX stays in EAX
//
// R2: the original reserves 0x8C bytes (sub esp,0x8c) and passes frame+0 to slots 18/20 and frame+0xC to slot 113 / 0x005B28D0; the frame here has the same size.
// Verified in the function lab (tests/lab/ZGEOM_vf064.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf064(void* self, void* /*edx*/, uint32_t a) {
    uint32_t frame[0x8C / 4];                                           // the original's 0x8C-byte local area
    uint32_t* const it = &frame[0];
    uint32_t* const tmp = &frame[0xC / 4];

    if ((static_cast<uint8_t>(h2::callThis<uint32_t>(0x005BDBA0, rdp(self, 0x8))) != 0u) && rdp(rdp(self, 0x10), 0x8) != nullptr) {
        h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 18, it);
        uint32_t h = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 20, it);
        while (frame[0] != 0u) {
            void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(
                h2::callThis<uint32_t>(0x0040D7D0, reinterpret_cast<const void*>(static_cast<uintptr_t>(h)))));
            if (obj != nullptr && rd<uint32_t>(obj, 0x28) != 0u && (rd<uint8_t>(obj, 0x20) & 8u) != 0u) {
                wr<uint32_t>(obj, 0x14, a);
                return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj));
            }
            h = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 20, it);
        }
    }
    h2::vcall<uint32_t>(self, 113, tmp, 1u);
    return h2::callThis<uint32_t>(0x005B28D0, tmp);
}

} // namespace h2::impl
