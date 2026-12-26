// ZGEOM::vf061 -- 0x0043DA30 -- look up an object through vf60 and mark it (bit 1 of its flags dword at +8).
//
//   void* __thiscall ZGEOM_vf061(ZGEOM* this, uint32_t a, uint32_t b);                               // RET 8; RETURNS the vf60 result p (callers use it)
//
// p = this.vf60(a, b);  if (p) p->0x8 |= 2;  return p;     (the original leaves the vf60 result in EAX on both paths)
// Verified in the function lab (tests/lab/ZGEOM_vf061.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZGEOM_vf061(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    void* const p = h2::vcall<void*>(self, 60, a, b);
    if (p != nullptr) wr<uint32_t>(p, 0x8, rd<uint32_t>(p, 0x8) | 2u);
    return p;
}

} // namespace h2::impl
