// ZLNKOBJ vtable slot 178 -- 0x0047C670 -- store the two arguments at +0x5C and +0x64.
// 
//   uint32_t __thiscall ZLNKOBJ_vf178(ZLNKOBJ* this, uint32_t a, uint32_t b);       // RET 8;  this->+0x5C = a;  this->+0x64 = b;  RETURNS b (arg2; EAX = the argument, callers use it)
//
// Verified in the function lab (tests/lab/ZLNKOBJ_vf178.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf178(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    wr<uint32_t>(self, 0x64, b);
    wr<uint32_t>(self, 0x5C, a);
    return b;
}

} // namespace h2::impl
