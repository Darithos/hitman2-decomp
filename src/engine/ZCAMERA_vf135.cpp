// ZCAMERA::vf135 -- 0x00431150 -- store the two int results of vf44 and vf45 of the given object as floats in this->0x4C / 0x50.
//
//   uint32_t __thiscall ZCAMERA_vf135(ZCAMERA* this, void* obj);                                      // RET 4; RETURNS the raw result of obj.vf45() (EAX; callers use it)
//
// this->0x4C = (float)obj.vf44();  this->0x50 = (float)obj.vf45();                                      // int32 -> float (FILD / FSTP), the first store happens before the second call
// The original returns with EAX = the result of the last call (vf45): it is only spilled to the stack for the FILD, never overwritten.
// Verified in the function lab (tests/lab/ZCAMERA_vf135.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCAMERA_vf135(void* self, void* /*edx*/, void* obj) {
    const int32_t w = h2::vcall<int32_t>(obj, 44);
    wr<float>(self, 0x4C, static_cast<float>(w));
    const uint32_t h = h2::vcall<uint32_t>(obj, 45);
    wr<float>(self, 0x50, static_cast<float>(static_cast<int32_t>(h)));
    return h;
}

} // namespace h2::impl
