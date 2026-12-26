// ZWINOBJSPRITEHOLDER::vf043 -- 0x005AEF00 -- the n-th element (0-based) of the enumeration (vf18 / vf21), or 0 when there are not enough.
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf043(ZWINOBJSPRITEHOLDER* this, uint32_t n);              // RET 4 (a null `this` gives 0)
//
// this.vf18(&cookie);  e = this.vf21(&cookie);  if (!e) return 0;
// for (;;) { if (n-- == 0) return e;  e = this.vf21(&cookie);  if (!e) return 0; }
// (`cookie` is a 12-byte local of the original; only its address is passed.) Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf043.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf043(void* self, void* /*edx*/, uint32_t n) {
    if (self == nullptr) return 0;
    uint32_t cookie[3];
    h2::vcall<void>(self, 18, &cookie[0]);
    uint32_t e = h2::vcall<uint32_t>(self, 21, &cookie[0]);
    if (e == 0) return 0;
    for (;;) {
        if (n-- == 0) return e;
        e = h2::vcall<uint32_t>(self, 21, &cookie[0]);
        if (e == 0) return 0;
    }
}

} // namespace h2::impl
