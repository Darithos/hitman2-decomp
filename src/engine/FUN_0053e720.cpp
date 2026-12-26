// FUN_0053e720 -- 0x0053E720 -- infodisplay.cpp: save method of an info-display element (writes its state to a save stream; the read side is FUN_0053e5b0):
// clears flag 0x40 of this+0x8, then for 4 records of 0x18 bytes at this+0x7E: four geometry pointers written as references (0x0042C0B0 with [+0x0], [+0x4], [+0x8], [+0xC])
// and two dwords ([+0x14], then [+0x10]); then the 16 dwords this+0xDE .. this+0x11A; then the bytes this+0x123 and this+0x122 (zero-extended).
//
//   uint32_t __thiscall FUN_0053e720(void* this, ZStream* s);   // RET 4
//
//   callees (all __thiscall on s, RET 4, return s in all of EAX): 0x0042C0B0 (write a geometry as a reference), 0x0042BDC0 (write dword), 0x0042BE00 (write byte).
// EAX: `mov al,1` after the last 0x0042BE00 call: (its result & ~0xFF) | 1.
// pad 0053E73E(2 bytes `mov edi,edi`, executed once before the loop) is not reproduced.
// Verified in the function lab (tests/lab/FUN_0053e720.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0053e720(void* self, void* /*edx*/, void* s) {
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    uint32_t e = 0x82;
    for (int k = 4; k != 0; --k) {
        h2::callThis<uint32_t>(0x0042C0B0, s, h2::rd<uint32_t>(self, e - 4));
        h2::callThis<uint32_t>(0x0042C0B0, s, h2::rd<uint32_t>(self, e));
        h2::callThis<uint32_t>(0x0042C0B0, s, h2::rd<uint32_t>(self, e + 4));
        h2::callThis<uint32_t>(0x0042C0B0, s, h2::rd<uint32_t>(self, e + 8));
        h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(self, e + 0x10));
        h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(self, e + 0xC));
        e += 0x18;
    }
    for (uint32_t off = 0xDE; off <= 0x11A; off += 4) h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(self, off));
    h2::callThis<uint32_t>(0x0042BE00, s, (uint32_t)h2::rd<uint8_t>(self, 0x123));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BE00, s, (uint32_t)h2::rd<uint8_t>(self, 0x122));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
