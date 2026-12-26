// ZWINOBJSPRITEHOLDER vtable slot 60 -- 0x005AF2B0 -- entry (index - 2) of a table, rebased: table[index - 2] + 4 * (2 - index), or 0 for a null entry.
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf060(ZWINOBJSPRITEHOLDER* this, const uint32_t* table);   // RET 4
//
// index = this->+0x18. entry = *(uint32_t*)((char*)table + 4 * index - 8); entry == 0 returns 0, otherwise returns entry + 4 * (2 - index) (32-bit wrap).
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf060.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf060(void* self, void* /*edx*/, const void* table) {
    const uint32_t index = rd<uint32_t>(self, 0x18);
    const uintptr_t at = reinterpret_cast<uintptr_t>(table) + index * 4u - 8u;           // 32-bit wrap
    const uint32_t entry = rd<uint32_t>(reinterpret_cast<const void*>(at), 0);
    if (entry == 0) return 0;
    return entry + (2 - index) * 4;
}

} // namespace h2::impl
