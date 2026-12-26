// ZSHOTOBJ vtable slot 132 -- 0x00487C90 -- set two dwords: this->+0x30 = a1, this->+0x2C = a2.
//
//   uint32_t __thiscall ZSHOTOBJ_vf132(ZSHOTOBJ* this, uint32_t a1, uint32_t a2);   // RET 8; RETURNS a1 (EAX = the first argument; callers use it)
//
// Verified in the function lab (tests/lab/ZSHOTOBJ_vf132.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSHOTOBJ_vf132(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    wr<uint32_t>(self, 0x30, a1);
    wr<uint32_t>(self, 0x2C, a2);
    return a1;
}

} // namespace h2::impl
