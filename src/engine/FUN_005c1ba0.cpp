// FUN_005c1ba0 -- 0x005C1BA0 -- pool iterator "next": walk a table of 16-bit slot indices and return the address of the next slot (base + stride * index), or 0 at the end.
//
//   uint32_t __thiscall FUN_005c1ba0(void* this);             // plain RET, no stack argument (callers FUN_00429B90 x3, FUN_00429F70, CQuadtree 0x005C7814: `mov ecx,..; call`); EAX = result (all of EAX)
//
//   fields: [+0x00] base, [+0x04] pointer to a u16 index table, [+0x08] end position, [+0x0C] stride, [+0x10] current position
//   pos = [+0x10] ; if (pos == [+0x08]) return 0 ;                          // `xor eax,eax`
//   idx = (u16)table[pos] ; [+0x10] = pos + 1 ; return stride * idx + base ;  // 32-bit wrap (IMUL / ADD)
//
// Verified in the function lab (tests/lab/FUN_005c1ba0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005c1ba0(void* self, void* /*edx*/) {
    uint32_t pos = h2::rd<uint32_t>(self, 0x10);
    if (pos == h2::rd<uint32_t>(self, 0x08)) return 0u;
    const void* const table = h2::rdp(self, 0x04);
    const uint32_t idx = h2::rd<uint16_t>(table, static_cast<uintptr_t>(pos) * 2u);
    ++pos;
    h2::wr<uint32_t>(self, 0x10, pos);
    return h2::rd<uint32_t>(self, 0x0C) * idx + h2::rd<uint32_t>(self, 0x00);
}

} // namespace h2::impl
