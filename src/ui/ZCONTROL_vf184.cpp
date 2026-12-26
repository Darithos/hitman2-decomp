// ZCONTROL::vf184 -- 0x004BFB10 -- unless this->0x70 == 0x20: vf180(2), vf189(), vf180(8).
//
//   uint32_t __thiscall ZCONTROL_vf184(ZCONTROL* this, uint32_t);                                     // RET 4 (the argument is not read); RETURNS the last vf180 result, or the CALLER's EAX on the early exit
//
// if (this->0x70 != 0x20) { this.vf180(2);  this.vf189();  return this.vf180(8); }  return <caller's EAX>;
// EAX AUDIT (ENTRY-EAX): with this->0x70 == 0x20 the original returns without ever writing EAX (the caller's EAX comes back unchanged); otherwise the result of
// the final vf180(8) call passes straight through (the vf180(2) and vf189 results are dropped). The second parameter is `entryEax` (the hook stub passes the
// caller's EAX in it).
// Verified in the function lab (tests/lab/ZCONTROL_vf184.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCONTROL_vf184(void* self, uint32_t entryEax, uint32_t) {
    if (rd<uint32_t>(self, 0x70) == 0x20u) return entryEax;
    h2::vcall<void>(self, 180, 2u);
    h2::vcall<void>(self, 189);
    return h2::vcall<uint32_t>(self, 180, 8u);
}

} // namespace h2::impl
