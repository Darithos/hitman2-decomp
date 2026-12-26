// ZWINOBJSPRITEHOLDER::vf011 -- 0x005AE130 -- the element of the enumeration (vf18 / vf21) whose first dword equals `value`, or null.
//
//   void* __thiscall ZWINOBJSPRITEHOLDER_vf011(ZWINOBJSPRITEHOLDER* this, uint32_t value);              // RET 4 (a null `this` gives null)
//
// this.vf18(&cookie);  e = this.vf21(&cookie);  while (e) { if (*(uint32_t*)e == value) return e;  e = this.vf21(&cookie); }  return null;
// (`cookie` is a 12-byte local of the original; only its address is passed.) Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf011.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWINOBJSPRITEHOLDER_vf011(void* self, void* /*edx*/, uint32_t value) {
    if (self == nullptr) return nullptr;
    uint32_t cookie[3];
    h2::vcall<void>(self, 18, &cookie[0]);
    void* e = h2::vcall<void*>(self, 21, &cookie[0]);
    while (e != nullptr) {
        if (rd<uint32_t>(e, 0) == value) return e;
        e = h2::vcall<void*>(self, 21, &cookie[0]);
    }
    return nullptr;
}

} // namespace h2::impl
