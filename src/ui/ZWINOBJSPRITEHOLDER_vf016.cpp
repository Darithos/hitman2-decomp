// ZWINOBJSPRITEHOLDER::vf016 -- 0x005AE210 -- like vf010, but a hit is also reported to vf17.
//
//   bool __thiscall ZWINOBJSPRITEHOLDER_vf016(ZWINOBJSPRITEHOLDER* this, uint32_t value);              // RET 4; bool in AL (a null `this` gives false)
//
// this.vf18(&cookie);  e = this.vf20(&cookie);  while (cookie[0]) { if (e == value) { this.vf17(&cookie);  return true; }  e = this.vf20(&cookie); }  return false;
// (`cookie` is a 12-byte local of the original; slot 20 writes it and only its first dword is tested.) Verified in the function lab
// (tests/lab/ZWINOBJSPRITEHOLDER_vf016.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZWINOBJSPRITEHOLDER_vf016(void* self, void* /*edx*/, uint32_t value) {
    if (self == nullptr) return false;
    uint32_t cookie[3];
    h2::vcall<void>(self, 18, &cookie[0]);
    uint32_t e = h2::vcall<uint32_t>(self, 20, &cookie[0]);
    while (cookie[0] != 0) {
        if (e == value) {
            h2::vcall<void>(self, 17, &cookie[0]);
            return true;
        }
        e = h2::vcall<uint32_t>(self, 20, &cookie[0]);
    }
    return false;
}

} // namespace h2::impl
