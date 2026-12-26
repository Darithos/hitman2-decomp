// ZWINOBJSPRITEHOLDER vtable slot 53 -- 0x005AF380 -- step a list cursor to the next node and return its rebased address.
//
//   void* __thiscall ZWINOBJSPRITEHOLDER_vf053(ZWINOBJSPRITEHOLDER* this, uint32_t* cursor);   // RET 4
//
// n = (*cursor == 0) ? this->+0x20 : *(uint32_t*)(*cursor);  *cursor = n;  returns 0 if n == 0, otherwise n + 4 * (2 - this->+0x18) (32-bit wrap).
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf053.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWINOBJSPRITEHOLDER_vf053(void* self, void* /*edx*/, void* cursor) {
    const uint32_t cur = rd<uint32_t>(cursor, 0x0);
    const uint32_t n = (cur == 0) ? rd<uint32_t>(self, 0x20) : rd<uint32_t>(rdp(cursor, 0x0), 0x0);
    wr<uint32_t>(cursor, 0x0, n);
    if (n == 0) return nullptr;
    return reinterpret_cast<void*>(static_cast<uintptr_t>(n + (2 - rd<uint32_t>(self, 0x18)) * 4));
}

} // namespace h2::impl
