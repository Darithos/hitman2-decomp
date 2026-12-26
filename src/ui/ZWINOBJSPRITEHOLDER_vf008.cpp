// ZWINOBJSPRITEHOLDER::vf008 -- 0x005AE010 -- walk the enumeration (vf18 / vf21); when the element equals `value`, tell vf17 and stop.
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf008(ZWINOBJSPRITEHOLDER* this, uint32_t value);          // RET 4; a null `this` does nothing; RETURNS (EAX): see below
//
// this.vf18(&cookie);  e = this.vf21(&cookie);  while (e) { if (e == value) return this.vf17(&cookie);  e = this.vf21(&cookie); }  return 0;
// (`cookie` is a 12-byte local of the original; only its address is passed.)
// EAX AUDIT (ENTRY-EAX): null `this` -> the original returns before writing EAX, so the CALLER's EAX comes back unchanged (the second parameter is `entryEax`, the hook
// stub passes the caller's EAX in it); the enumeration running dry -> EAX is the last vf21 result, which is 0; a match -> the vf17 result passes straight through.
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf008.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf008(void* self, uint32_t entryEax, uint32_t value) {
    if (self == nullptr) return entryEax;
    uint32_t cookie[3];
    h2::vcall<void>(self, 18, &cookie[0]);
    uint32_t e = h2::vcall<uint32_t>(self, 21, &cookie[0]);
    while (e != 0) {
        if (e == value) {
            return h2::vcall<uint32_t>(self, 17, &cookie[0]);
        }
        e = h2::vcall<uint32_t>(self, 21, &cookie[0]);
    }
    return e;                                                   // 0: the last vf21 result
}

} // namespace h2::impl
