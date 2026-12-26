// ZWINOBJSPRITEHOLDER vtable slot 18 -- 0x005AE270 -- fill a 3-dword record (this->+0x04, 0, 1) and clear bit 31 of this->+0x0C.
//
//   uint32_t* __thiscall ZWINOBJSPRITEHOLDER_vf018(ZWINOBJSPRITEHOLDER* this, uint32_t rec[3]);   // RET 4; RETURNS rec (EAX = the argument), callers use it
//
// Order of the memory operations: rec[1] = 0, rec[2] = 1, rec[0] = this->+0x04 (read after the first two stores), this->+0x0C &= 0x7FFFFFFF.
// The original loads `rec` into EAX first and never touches EAX again, so it returns rec.
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf018.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWINOBJSPRITEHOLDER_vf018(void* self, void* /*edx*/, void* rec) {
    wr<uint32_t>(rec, 0x4, 0);
    wr<uint32_t>(rec, 0x8, 1);
    wr<uint32_t>(rec, 0x0, rd<uint32_t>(self, 0x4));
    wr<uint32_t>(self, 0xC, rd<uint32_t>(self, 0xC) & 0x7FFFFFFFu);
    return rec;
}

} // namespace h2::impl
