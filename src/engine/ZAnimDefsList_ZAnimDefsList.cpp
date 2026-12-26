// ZAnimDefsList_ZAnimDefsList -- 0x00457860 -- constructor of ZAnimDefsList (zmovement.cpp): vtable 0x00646600, index -1, empty list header and a zeroed table of 24 dwords.
//
//   ZAnimDefsList* __thiscall ZAnimDefsList(void* this);   // plain RET, no stack argument; EAX = this
//   this[0x00] = 0x00646600 (vtable) ; this[0x04] = -1 ; this[0x08] = 0 ; this[0x0C] = 0 ; this[0x10] = 0 ;
//   memset(this+0x14, 0, 0x18 * 4)    // rep stosd, ECX = 0x18, EAX = 0
// The original also compares this+0x10 and this+0x0C with two slots of its OWN stack frame (the pushed ECX / ESI copies) and skips the zero store when they are equal: an object never
// lives in the constructor's own frame, so those compares are always "not equal" and both stores always happen (see the limits in the test). The stack slots themselves are never read.
// Verified in tests/lab/ZAnimDefsList_ZAnimDefsList.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZAnimDefsList_ZAnimDefsList(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x0C, 0u);
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::wr<uint32_t>(self, 0x00, 0x00646600u);
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::wr<uint32_t>(self, 0x0C, 0u);
    h2::wr<uint32_t>(self, 0x08, 0u);
    h2::wr<uint32_t>(self, 0x04, 0xFFFFFFFFu);
    for (uint32_t off = 0x14; off < 0x14 + 0x18 * 4; off += 4) h2::wr<uint32_t>(self, off, 0u);
    return (uint32_t)(uintptr_t)self;
}

} // namespace h2::impl
