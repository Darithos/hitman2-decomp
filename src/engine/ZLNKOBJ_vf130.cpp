// ZLNKOBJ::vf130 -- 0x0047C630 -- ask the secondary object first, then the primary one (vf6 on both).
//
//   uint32_t __thiscall ZLNKOBJ_vf130(ZLNKOBJ* this, uint32_t a);                                     // RET 4
//
// if (!this->0x5C) return 0;
// if (this->0x60) { r = this->0x60.vf6(a);  if (r) return r; }
// return this->0x5C.vf6(a);
// Verified in the function lab (tests/lab/ZLNKOBJ_vf130.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf130(void* self, void* /*edx*/, uint32_t a) {
    if (rd<uint32_t>(self, 0x5C) == 0) return 0;
    void* const second = rdp(self, 0x60);
    if (second != nullptr) {
        const uint32_t r = h2::vcall<uint32_t>(second, 6, a);
        if (r != 0) return r;
    }
    return h2::vcall<uint32_t>(rdp(self, 0x5C), 6, a);
}

} // namespace h2::impl
