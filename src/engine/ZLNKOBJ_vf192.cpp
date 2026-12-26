// ZLNKOBJ::vf192 -- 0x0047D190 -- true as soon as vf191(i) is true for some i in [0, this->0x20).
//
//   bool __thiscall ZLNKOBJ_vf192(ZLNKOBJ* this);                                                     // RET, bool in AL
//
// n = this->0x20;  for (i = 0; i != n; ++i) if (this.vf191(i)) return true;  return false;      // n == 0 returns false at once
// Verified in the function lab (tests/lab/ZLNKOBJ_vf192.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZLNKOBJ_vf192(void* self, void* /*edx*/) {
    const uint32_t n = rd<uint32_t>(self, 0x20);
    if (n == 0) return false;
    uint32_t i = 0;
    do {
        if (h2::vcall<bool>(self, 191, i)) return true;
        ++i;
    } while (i != n);
    return false;
}

} // namespace h2::impl
