// ZLNKOBJ vtable slot 179 -- 0x0047C690 -- store the two arguments at +0x60 and +0x68.
// 
//   uint32_t __thiscall ZLNKOBJ_vf179(ZLNKOBJ* this, uint32_t a, uint32_t b);       // RET 8;  this->+0x60 = a;  this->+0x68 = b;  RETURNS b (EAX = the 2nd stack argument)
//
// EAX AUDIT: the original loads b ([esp+8]) into EAX and a ([esp+4]) into EDX, stores them and returns with EAX = b; callers read EAX, so b is returned here.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf179.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf179(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    wr<uint32_t>(self, 0x68, b);
    wr<uint32_t>(self, 0x60, a);
    return b;
}

} // namespace h2::impl
