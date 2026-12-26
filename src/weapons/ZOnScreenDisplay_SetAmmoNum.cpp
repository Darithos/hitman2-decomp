// ZOnScreenDisplay_SetAmmoNum -- 0x00563540 -- on-screen ammo display: remember the previous number and store the new one; when this+0x611 (the current slot index) is >= 0
// write the number through the two pointers kept in the 0x2C-byte slot records of that index.
//
//   uint32_t __thiscall ZOnScreenDisplay_SetAmmoNum(void* this, uint32_t num);   // RET 4, no callee, no globals
//   this+0x619 = this+0x615 (old) ; this+0x615 = num ;
//   idx = (int)this+0x611 ; if (idx > -1) { **(this + idx*0x2C + 0x1D9) = num ; idx = this+0x611 (RE-READ, the store may alias it) ; **(this + idx*0x2C + 0x205) = num ; }
//   EAX AT THE RET: idx (signed compare, idx <= -1) on the skipped path, else the re-read idx * 0x2C (the last value `imul eax,eax,0x2c` leaves). Both paths write all of EAX.
// Verified in tests/lab/ZOnScreenDisplay_SetAmmoNum.cpp (including the alias case where the first store hits this+0x611).
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZOnScreenDisplay_SetAmmoNum(void* self, void* /*edx*/, uint32_t num) {
    const uint32_t old = rd<uint32_t>(self, 0x615);
    wr<uint32_t>(self, 0x619, old);
    const int32_t idx = rd<int32_t>(self, 0x611);
    wr<uint32_t>(self, 0x615, num);
    if (idx <= -1) return static_cast<uint32_t>(idx);
    wr<uint32_t>(rdp(self, static_cast<uint32_t>(idx) * 0x2Cu + 0x1D9u), 0, num);
    const uint32_t off = rd<uint32_t>(self, 0x611) * 0x2Cu;
    wr<uint32_t>(rdp(self, off + 0x205u), 0, num);
    return off;
}

} // namespace h2::impl
