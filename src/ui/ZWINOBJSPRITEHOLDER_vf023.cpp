// ZWINOBJSPRITEHOLDER vtable slot 23 -- 0x005AE370 -- step a (block, cursor) pair backwards; returns the element address or 0.
//
//   void* __thiscall ZWINOBJSPRITEHOLDER_vf023(ZWINOBJSPRITEHOLDER* this, uint32_t state[2]);   // RET 4
//
// state[0] = block pointer (first dword of a block = next block, elements from block+0x10), state[1] = signed element cursor.
// block == 0: return 0 (nothing written). Otherwise state[1] -= this->+0x18; if the result is negative (sign bit): state[0] = block->+0x00 (stored
// even when 0); if that is 0 return 0; else state[1] = this->+0x10 - this->+0x18 (not tested again). Return state[0] + 0x10 + 4 * state[1].
//
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf023.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWINOBJSPRITEHOLDER_vf023(void* self, void* /*edx*/, void* state) {
    if (rd<uint32_t>(state, 0x0) == 0) return nullptr;
    const uint32_t cursor = rd<uint32_t>(state, 0x4) - rd<uint32_t>(self, 0x18);
    wr<uint32_t>(state, 0x4, cursor);
    if (static_cast<int32_t>(cursor) < 0) {
        const uint32_t next = rd<uint32_t>(rdp(state, 0x0), 0x0);
        wr<uint32_t>(state, 0x0, next);
        if (next == 0) return nullptr;
        wr<uint32_t>(state, 0x4, rd<uint32_t>(self, 0x10) - rd<uint32_t>(self, 0x18));
    }
    const uint32_t addr = rd<uint32_t>(state, 0x0) + rd<uint32_t>(state, 0x4) * 4 + 0x10;
    return reinterpret_cast<void*>(static_cast<uintptr_t>(addr));
}

} // namespace h2::impl
