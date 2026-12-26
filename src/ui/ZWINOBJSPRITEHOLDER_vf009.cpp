// ZWINOBJSPRITEHOLDER::vf009 -- 0x005AE0D0 -- is `value` one of the elements of the enumeration (vf18 / vf21)?
//
//   bool __thiscall ZWINOBJSPRITEHOLDER_vf009(ZWINOBJSPRITEHOLDER* this, uint32_t value);              // RET 4; 1 or 0 (a null `this` gives 0)
//
// this.vf18(&cookie);  e = this.vf21(&cookie);  while (e) { if (e == value) return 1;  e = this.vf21(&cookie); }  return 0;
// (`cookie` is a 12-byte local of the original; only its address is passed.) Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf009.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf009(void* self, void* /*edx*/, uint32_t value) {
    if (self == nullptr) return 0;
    uint32_t cookie[3];
    h2::vcall<void>(self, 18, &cookie[0]);
    uint32_t e = h2::vcall<uint32_t>(self, 21, &cookie[0]);
    while (e != 0) {
        if (e == value) return 1;
        e = h2::vcall<uint32_t>(self, 21, &cookie[0]);
    }
    return 0;
}

} // namespace h2::impl
