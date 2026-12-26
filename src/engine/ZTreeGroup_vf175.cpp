// ZTreeGroup vtable slot 175 -- 0x00455DD0 -- hand out a pointer into the data block that +0x7B points to, and return one 16-bit value from it.
// 
//   uint16_t __thiscall ZTreeGroup_vf175(ZTreeGroup* this, void** out);                // RET 4; result in AX
// 
// *out = 0;  p = this->+0x7B (an unaligned dword);  p == 0 -> return 0;  *out = p + 0x404;  return the word at (this->+0x7B, read again) + 0x2.
// The re-read matters when `out` points into the object or the block.
//
// Verified in the function lab (tests/lab/ZTreeGroup_vf175.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint16_t __fastcall ZTreeGroup_vf175(void* self, void* /*edx*/, void* out) {
    wr<uint32_t>(out, 0, 0);
    const uint32_t p = rd<uint32_t>(self, 0x7B);
    if (p == 0) return 0;
    wr<uint32_t>(out, 0, p + 0x404);
    return rd<uint16_t>(rdp(self, 0x7B), 0x2);
}

} // namespace h2::impl
