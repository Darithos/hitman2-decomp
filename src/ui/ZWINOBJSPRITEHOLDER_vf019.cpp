// ZWINOBJSPRITEHOLDER vtable slot 19 -- 0x005AE2A0 -- fill a 3-dword record (this->+0x08, that object's +0x08, -1) and clear bit 31 of this->+0x0C.
//
//   uint32_t* __thiscall ZWINOBJSPRITEHOLDER_vf019(ZWINOBJSPRITEHOLDER* this, uint32_t rec[3]);   // RET 4; RETURNS rec (the first stack argument is left in EAX; callers use it)
//
// Order: rec[2] = 0xFFFFFFFF; rec[0] = this->+0x08; P = this->+0x08 (read again); if P != 0: rec[1] = P->+0x08 (otherwise rec[1] is left alone);
// this->+0x0C &= 0x7FFFFFFF. Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf019.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWINOBJSPRITEHOLDER_vf019(void* self, void* /*edx*/, void* rec) {
    wr<uint32_t>(rec, 0x8, 0xFFFFFFFFu);
    wr<uint32_t>(rec, 0x0, rd<uint32_t>(self, 0x8));
    const void* p = rdp(self, 0x8);
    if (p) wr<uint32_t>(rec, 0x4, rd<uint32_t>(p, 0x8));
    wr<uint32_t>(self, 0xC, rd<uint32_t>(self, 0xC) & 0x7FFFFFFFu);
    return rec;
}

} // namespace h2::impl
