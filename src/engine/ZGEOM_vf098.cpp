// ZGEOM vtable slot 98 -- 0x0043ED50 -- the gap between two bounding spheres: distance(centre of this, centre of other) - (radius of this + radius of other).
//
//   float __thiscall ZGEOM_vf098(ZGEOM* this, ZGEOM* other);         // RET 4; the result is a float in ST0
//
// vecB[3] = vecA[3] = 0;  this.vf34(&vecA);  other.vf34(&vecB);        // slot 34 (0x88): fills a 3-float position
// rOther = other->0x8->0x4C;  rThis = this->0x8->0x4C;                 // read AFTER both calls, as raw dwords (integer moves in the original: no x87 involved)
// d = 0x005C1E00(&vecA in ECX, &vecB in EDX);                          // __fastcall-style, RET 0: float distance in ST0
// return d - (rThis + rOther);                                         // fld [rThis]; fadd [rOther]; fsubp   (all x87)
//
// The original's frame is 7 dwords (sub esp,0x1C): [0] a scratch dword (the original keeps rOther there; not needed here), [1..3] vecB (at E-0x18), [4..6] vecA (at E-0xC), E = the return address.
// vf34 is handed &vecB and may write up to the frame's end (24 bytes, clobbering vecA), so the two vectors are carved out of one 7-dword array in the same
// layout. Both vectors are zeroed first (the original stores six zeros): a vf34 that writes fewer than three floats leaves the zeros.
// The operations run as float x87 arithmetic in the original's order (compiled /arch:IA32 like the injected DLL), so any control-word precision behaves as in the original.
// Verified in the function lab (tests/lab/ZGEOM_vf098.cpp, also at FNLAB_PC=24 and 64). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

float __fastcall ZGEOM_vf098(void* self, void* /*edx*/, void* other) {
    uint32_t frame[7];                                    // frame[0] scratch, vecB = frame[1..3], vecA = frame[4..6]
    uint32_t* const vecB = &frame[1];
    uint32_t* const vecA = &frame[4];
    frame[0] = 0;
    for (int i = 0; i < 3; ++i) { vecA[i] = 0; vecB[i] = 0; }
    h2::vcall<uint32_t>(self, 34, vecA);
    h2::vcall<uint32_t>(other, 34, vecB);
    const uint32_t rOther = rd<uint32_t>(rdp(other, 8), 0x4C);
    const uint32_t rThis = rd<uint32_t>(rdp(self, 8), 0x4C);
    typedef float(__fastcall * DistFn)(const void* ecx, const void* edx);
    const float dist = reinterpret_cast<DistFn>(h2::resolveCall(0x005C1E00))(vecA, vecB);
    float fThis, fOther;
    std::memcpy(&fThis, &rThis, 4);
    std::memcpy(&fOther, &rOther, 4);
    return dist - (fThis + fOther);
}

} // namespace h2::impl
