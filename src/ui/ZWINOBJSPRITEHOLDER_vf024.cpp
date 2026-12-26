// ZWINOBJSPRITEHOLDER vtable slot 24 -- 0x005AE4A0 -- address of the element just past a (block, count) pair: block + 0x10 + 4 * count.
//
//   void* __thiscall ZWINOBJSPRITEHOLDER_vf024(ZWINOBJSPRITEHOLDER* this, const uint32_t pair[2]);   // RET 4
//
// pair[0] = block pointer, pair[1] = element count. `this` is not used; the result is pure arithmetic (no dereference). 32-bit wrap.
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf024.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWINOBJSPRITEHOLDER_vf024(void* /*self*/, void* /*edx*/, const void* pair) {
    const uint32_t count = rd<uint32_t>(pair, 0x4);
    const uint32_t block = rd<uint32_t>(pair, 0x0);
    return reinterpret_cast<void*>(static_cast<uintptr_t>(block + count * 4 + 0x10));
}

} // namespace h2::impl
