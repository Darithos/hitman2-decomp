// ZGEOM::vf105 -- 0x0043C8D0 -- ask `maker` for an object (using this object's defaults for omitted arguments) and keep it only if vf104 accepts it.
//
//   uint32_t __thiscall ZGEOM_vf105(ZGEOM* this, void* maker, uint32_t b, uint32_t c, uint32_t d, uint32_t unused);   // RET 0x14; the object or 0
//
// (the fifth stack dword is popped by the RET but never read)
// if (!this.vf9()) return 0;
// if (!c) c = this->0x4;  if (!d) d = *(uint32_t*)this->0xC;
// r = maker.vf158(c, d, 0, 1);
// return this.vf104(r, b) ? 0 : r;                                 // only AL of the vf104 result is tested
// Verified in the function lab (tests/lab/ZGEOM_vf105.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf105(void* self, void* /*edx*/, void* maker, uint32_t b, uint32_t c, uint32_t d, uint32_t /*unused*/) {
    if (h2::vcall<uint32_t>(self, 9) == 0) return 0;
    if (c == 0) c = rd<uint32_t>(self, 0x4);
    if (d == 0) d = rd<uint32_t>(rdp(self, 0xC), 0);
    const uint32_t r = h2::vcall<uint32_t>(maker, 158, c, d, 0u, 1u);
    const bool rejected = h2::vcall<bool>(self, 104, r, b);
    return rejected ? 0u : r;
}

} // namespace h2::impl
