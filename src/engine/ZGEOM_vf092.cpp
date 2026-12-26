// ZGEOM vtable slot 92 -- 0x0043D050 -- is the vector `v` inside the box whose half-extents are the three floats at box+0x40 / +0x44 / +0x48?
// 
//   bool __thiscall ZGEOM_vf092(ZGEOM* this, const float v[3]);              // RET 4;  box = this->+0x08
// 
// true when |v.x| <= ext.x, |v.y| <= ext.y and |v.z| <= ext.z. The absolute value clears the sign bit; a NaN on either side compares as "not outside".
//
// Verified in the function lab (tests/lab/ZGEOM_vf092.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZGEOM_vf092(void* self, void* /*edx*/, const void* v) {
    void* box = rdp(self, 0x08);
    for (uintptr_t i = 0; i < 3; ++i) {
        const uint32_t bits = rd<uint32_t>(v, 4 * i) & 0x7FFFFFFFu;
        float a;
        std::memcpy(&a, &bits, sizeof a);
        if (a > rd<float>(box, 0x40 + 4 * i)) return false;
    }
    return true;
}

} // namespace h2::impl
