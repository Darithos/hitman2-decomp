// ZWINOBJSPRITEHOLDER vtable slot 21 -- 0x005AE2F0 -- step a (block, index) cursor to the next element of the chunked list; returns its address or 0.
//
//   void* __thiscall ZWINOBJSPRITEHOLDER_vf021(ZWINOBJSPRITEHOLDER* this, uint32_t cursor[2]);  // RET 4
//
// cursor[0] = block pointer (next-block pointer at block+0x04, elements from block+0x10), cursor[1] = element index.
// 1. If cursor[1] == this->+0x10: cursor[1] = 0 and cursor[0] = cursor[0]->+0x04 (no null test).
// 2. If cursor[0] == 0: return 0.
// 3. idx = cursor[1]; if idx == (this->+0x08)->+0x08 and cursor[0]->+0x04 == 0: cursor[0] = 0, return 0.
// 4. cursor[1] = idx + this->+0x18; return cursor[0] + 0x10 + 4 * idx.
//
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf021.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWINOBJSPRITEHOLDER_vf021(void* self, void* /*edx*/, void* cursor) {
    if (rd<uint32_t>(cursor, 0x4) == rd<uint32_t>(self, 0x10)) {
        const void* block = rdp(cursor, 0x0);
        wr<uint32_t>(cursor, 0x4, 0);
        wr<uint32_t>(cursor, 0x0, rd<uint32_t>(block, 0x4));
    }
    uint8_t* block = static_cast<uint8_t*>(rdp(cursor, 0x0));
    if (!block) return nullptr;
    const void* container = rdp(self, 0x8);
    const uint32_t idx = rd<uint32_t>(cursor, 0x4);
    if (idx == rd<uint32_t>(container, 0x8) && rd<uint32_t>(block, 0x4) == 0) {
        wr<uint32_t>(cursor, 0x0, 0);
        return nullptr;
    }
    wr<uint32_t>(cursor, 0x4, rd<uint32_t>(self, 0x18) + idx);
    return block + 0x10 + static_cast<uintptr_t>(idx) * 4;
}

} // namespace h2::impl
