// FUN_0053e5b0 -- 0x0053E5B0 -- infodisplay.cpp: load method of an info-display element (reads its state back from a save stream; the write side is FUN_0053e720):
// clears flag 0x40 of this+0x8, then for 4 records of 0x18 bytes at this+0x7E: four geometry references (0x0042C0E0 on +0x0, +0x4, +0x8, +0xC) and two dwords (+0x14, then
// +0x10); then the 16 dwords this+0xDE .. this+0x11A; then the bytes this+0x123 and this+0x122.
//
//   uint32_t __thiscall FUN_0053e5b0(void* this, ZStream* s);   // RET 4
//
//   callees (all __thiscall on s, RET 4, return s in all of EAX): 0x0042C0E0 (read a geometry reference into *p), 0x0042BDE0 (read dword into *p), 0x0042BE20 (read byte into *p).
// EAX: `mov al,1` after the last 0x0042BE20 call: (its result & ~0xFF) | 1.
// pad 0053E5CE(2 bytes `mov edi,edi`, executed once before the loop) is not reproduced.
// Verified in the function lab (tests/lab/FUN_0053e5b0.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0053e5b0(void* self, void* /*edx*/, void* s) {
    uint8_t* const p = (uint8_t*)self;
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    uint8_t* e = p + 0x82;
    for (int k = 4; k != 0; --k) {
        h2::callThis<uint32_t>(0x0042C0E0, s, e - 4);
        h2::callThis<uint32_t>(0x0042C0E0, s, e);
        h2::callThis<uint32_t>(0x0042C0E0, s, e + 4);
        h2::callThis<uint32_t>(0x0042C0E0, s, e + 8);
        h2::callThis<uint32_t>(0x0042BDE0, s, e + 0x10);
        h2::callThis<uint32_t>(0x0042BDE0, s, e + 0xC);
        e += 0x18;
    }
    for (uint32_t off = 0xDE; off <= 0x11A; off += 4) h2::callThis<uint32_t>(0x0042BDE0, s, p + off);
    h2::callThis<uint32_t>(0x0042BE20, s, p + 0x123);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BE20, s, p + 0x122);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
