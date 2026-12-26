// ZWINOBJSPRITEHOLDER vtable slot 12 -- 0x005AE180 -- the dword stored at element `index` of a chunked array (0 when index >= the element count).
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf012(ZWINOBJSPRITEHOLDER* this, int32_t index);   // RET 4
//
// this->+0x04 head chunk (next-chunk pointer at chunk+0x04, elements from chunk+0x10), this->+0x0C low 31 bits = elements per chunk,
// this->+0x14 element count, this->+0x18 element size in dwords. All comparisons are signed. A negative index is not rejected (it stays in the head
// chunk). A chunk size of 0 loops forever in the original; so does this. Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf012.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf012(void* self, void* /*edx*/, int32_t index) {
    if (index >= rd<int32_t>(self, 0x14)) return 0;
    const int32_t perChunk = static_cast<int32_t>(rd<uint32_t>(self, 0x0C) & 0x7FFFFFFFu);
    uint8_t* chunk = static_cast<uint8_t*>(rdp(self, 0x04));
    int32_t i = index;
    while (i >= perChunk) {
        chunk = static_cast<uint8_t*>(rdp(chunk, 0x04));
        i -= perChunk;
    }
    const int32_t dwords = static_cast<int32_t>(static_cast<uint32_t>(rd<int32_t>(self, 0x18)) * static_cast<uint32_t>(i));
    return rd<uint32_t>(chunk + 0x10 + static_cast<ptrdiff_t>(dwords) * 4, 0);
}

} // namespace h2::impl
