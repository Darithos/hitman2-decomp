// ZWaypointAlarm::vf128 -- 0x005102F0 -- length of the vector the object reports (vf34), after this has seen it (vf36).
//
//   float __thiscall ZWaypointAlarm_vf128(ZWaypointAlarm* this, void* obj);                            // RET 4; the length is returned in ST0
//
// float v[3] = {0, 0, 0};  obj.vf34(&v);  this.vf36(&v);  return sqrt((v[1]*v[1] + v[2]*v[2]) + v[0]*v[0]);       // v: 12-byte local, only its address is passed
// (x87: the squares are exact, the sums and the square root are rounded to double precision, the result is rounded to float -- same as FSQRT at the
// lab's 53-bit precision.) Verified in the function lab (tests/lab/ZWaypointAlarm_vf128.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

float __fastcall ZWaypointAlarm_vf128(void* self, void* /*edx*/, void* obj) {
    float v[3] = {0.0f, 0.0f, 0.0f};
    h2::vcall<void>(obj, 34, &v[0]);
    h2::vcall<void>(self, 36, &v[0]);
    const double y = v[1], z = v[2], x = v[0];
    return static_cast<float>(std::sqrt((y * y + z * z) + x * x));
}

} // namespace h2::impl
