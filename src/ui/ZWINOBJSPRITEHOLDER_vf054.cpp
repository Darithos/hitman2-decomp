// ZWINOBJSPRITEHOLDER vtable slot 54 -- 0x005AF530 -- rebased address of the node stored in a cursor, or 0 when the cursor is empty.
//
//   void* __thiscall ZWINOBJSPRITEHOLDER_vf054(ZWINOBJSPRITEHOLDER* this, const uint32_t* cursor);   // RET 4
//
// n = *cursor; returns 0 if n == 0, otherwise n + 4 * (2 - this->+0x18) (32-bit wrap). Writes nothing.
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf054.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWINOBJSPRITEHOLDER_vf054(void* self, void* /*edx*/, const void* cursor) {
    const uint32_t n = rd<uint32_t>(cursor, 0x0);
    if (n == 0) return nullptr;
    return reinterpret_cast<void*>(static_cast<uintptr_t>(n + (2 - rd<uint32_t>(self, 0x18)) * 4));
}

} // namespace h2::impl
