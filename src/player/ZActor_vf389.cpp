// ZActor::vf389 -- 0x0046A050 -- this->0x6A2 when a chain of virtual queries holds, else 0.
//
//   uint32_t __thiscall ZActor_vf389(ZActor* this);                                                   // RET
//
// p = this.vf309();  if (!p) return 0;  if (!p.vf115(0x1007D2)) return 0;                            // only AL of vf115 is tested
// r = p.vf203().vf196();  return (r == 2 || (r > 3 && r <= 6)) ? this->0x6A2 : 0;                    // signed compare; this->0x6A2 is unaligned
// Verified in the function lab (tests/lab/ZActor_vf389.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_vf389(void* self, void* /*edx*/) {
    void* const p = h2::vcall<void*>(self, 309);
    if (p == nullptr) return 0;
    if (!h2::vcall<bool>(p, 115, 0x1007D2u)) return 0;
    void* const q = h2::vcall<void*>(p, 203);
    const int32_t r = h2::vcall<int32_t>(q, 196);
    if (r == 2 || (r > 3 && r <= 6)) return rd<uint32_t>(self, 0x6A2);
    return 0;
}

} // namespace h2::impl
