// ZCAMERA_UpdateAlwaysDrawGeoms -- 0x00430070 -- (zcamera.cpp) for every entry el of the pointer array at this+0x20 (count at this+0x28): calls 0x005BD0E0(el; P1, P2) (thiscall, two
// out pointers, RET 8), then this->vf[38] (offset 0x98; two stack arguments P1, P2) and finally 0x005BDE10(el; a1, this, P1, P2, 0) (thiscall, five stack arguments, RET 0x14); P1 / P2 point
// into a 0x30-byte frame (P2 = the frame start, P1 = P2 + 0xC). The count is re-read after each iteration and the loop runs until the counter EQUALS it (`cmp ebx,eax ; jnz`).
//
//   uint32_t __thiscall ZCAMERA_UpdateAlwaysDrawGeoms(void* this, uint32_t a1);   // RET 4; EAX = [this+0x28] as last read (0 for an empty list), full
//
// Frame: `sub esp,0x30`: the callees may write the whole 0x30 bytes (R2), so the local is a 12-dword array. Slot 38 is read at offset 0x98 of this's own vtable (receiver = this, the ZCAMERA
// family; no constructor store in this function); the original's code after the call is ESP-relative so the slot pops exactly the 2 pushed dwords.
// Verified in the function lab (tests/lab/ZCAMERA_UpdateAlwaysDrawGeoms.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZCAMERA_UpdateAlwaysDrawGeoms(void* self, void* /*edx*/, uint32_t a1) {
    uint32_t local[12];                                              // original: sub esp,0x30
    uint32_t count = h2::rd<uint32_t>(self, 0x28);
    if (count != 0) {
        const uint32_t p2 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&local[0]));
        const uint32_t p1 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&local[3]));
        uint32_t i = 0;
        uint32_t off = 0x20u;
        do {
            void* const el = h2::rdp(self, off);
            h2::callThis<uint32_t>(0x005BD0E0, el, p1, p2);
            h2::vcall<uint32_t>(self, 38, p1, p2);                   // offset 0x98
            h2::callThis<uint32_t>(0x005BDE10, el, a1, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), p1, p2, 0u);
            count = h2::rd<uint32_t>(self, 0x28);
            ++i;
            off += 4u;
        } while (i != count);
    }
    return count;
}

} // namespace h2::impl
