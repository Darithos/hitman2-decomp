// ZWINOBJSPRITEHOLDER::vf035 -- 0x005AEF60 -- this->0x14 minus the vf5 result of the object at this->0x24 (when there is one).
//
//   int32_t __thiscall ZWINOBJSPRITEHOLDER_vf035(ZWINOBJSPRITEHOLDER* this);                           // RET
//
// o = this->0x24;  if (!o) return this->0x14;  return this->0x14 - o.vf5();                              // this->0x14 is read after the call
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf035.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

int32_t __fastcall ZWINOBJSPRITEHOLDER_vf035(void* self, void* /*edx*/) {
    void* const obj = rdp(self, 0x24);
    if (obj == nullptr) return rd<int32_t>(self, 0x14);
    const int32_t r = h2::vcall<int32_t>(obj, 5);
    return rd<int32_t>(self, 0x14) - r;
}

} // namespace h2::impl
