// ZWINOBJSPRITEHOLDER vtable slot 13 -- 0x005AE1C0 -- the address of element `index` of the chunked array of vf012 (0 when index >= the element count).
//
//   void* __thiscall ZWINOBJSPRITEHOLDER_vf013(ZWINOBJSPRITEHOLDER* this, int32_t index);       // RET 4
//
// Same walk as ZWINOBJSPRITEHOLDER_vf012 (see there) but returns chunk + 0x10 + 4 * (elementSize * indexInChunk) instead of reading it.
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf013.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWINOBJSPRITEHOLDER_vf013(void* self, void* /*edx*/, int32_t index) {
    if (index >= rd<int32_t>(self, 0x14)) return nullptr;
    const int32_t perChunk = static_cast<int32_t>(rd<uint32_t>(self, 0x0C) & 0x7FFFFFFFu);
    uint8_t* chunk = static_cast<uint8_t*>(rdp(self, 0x04));
    int32_t i = index;
    while (i >= perChunk) {
        chunk = static_cast<uint8_t*>(rdp(chunk, 0x04));
        i -= perChunk;
    }
    const int32_t dwords = static_cast<int32_t>(static_cast<uint32_t>(rd<int32_t>(self, 0x18)) * static_cast<uint32_t>(i));
    return chunk + 0x10 + static_cast<ptrdiff_t>(dwords) * 4;
}

} // namespace h2::impl
