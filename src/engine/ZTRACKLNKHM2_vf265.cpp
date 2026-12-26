// ZTRACKLNKHM2::vf265 -- 0x005096B0 -- is vf337() zero?
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf265(ZTRACKLNKHM2* this);                                           // RET; EAX is exactly 0 or 1
//
// return this.vf337() == 0;
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf265.cpp). Not hooked into the game.
#include <cmath>
// Returns a FULL dword (0 or 1) like the original (which ends in mov/xor/sbb/inc eax): a `bool` return leaves junk in EAX bits 8..31 and callers that test EAX would take the
// wrong branch (tools/audit_bool.py).
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTRACKLNKHM2_vf265(void* self, void* /*edx*/) {
    return h2::vcall<uint32_t>(self, 337) == 0 ? 1u : 0u;
}

} // namespace h2::impl
