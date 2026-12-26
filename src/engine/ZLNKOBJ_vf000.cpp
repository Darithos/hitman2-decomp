// ZLNKOBJ vtable slot 0 -- 0x0047BCB0 -- ZSHAPE-style base call, then fit the radius of the bounding box held by the shape object at this->0x8:
// fetch its 3 extents, take the largest, set the radius sqrt(3*m*m)+1 on the shape and store the (m,m,m) box back.
//
//   uint32_t __thiscall ZLNKOBJ_vf000(ZLNKOBJ* this);                                 // RET; EAX = the result of the LAST call (0x005BA9B0), see below
//
// callThis(0x004552B0, this);                                                       // base class method, result ignored
// float v[3];  callThis(0x005BCC30, shape = this->0x8, v);                           // shape writes 3 floats (12 bytes) into the local (the original's frame room is exactly 12 bytes)
// m = v[0];  if (m < v[1]) m = v[1];  if (m < v[2]) m = v[2];                         // x87 compares on floats: NaN never replaces (unordered keeps ST0), equal keeps
// v[0] = v[1] = v[2] = (float)m;
// callThis(0x005BBCC0, this->0x8, (float)(sqrt(m*m*3.0f) + 1.0f));                    // 3.0f = [0x0063B87C], 1.0f = [0x0063B7E8]; each op in x87 double, rounded to float on the FSTP
// return callThis(0x005BA9B0, this->0x8, v);                                         // the shape's method sets its extents from v and returns (flags | 0x100000) in EAX
//
// this->0x8 is re-read before every call (the original reloads it each time). x87: the max is kept in ST0 from the first float load, so a signalling NaN extent is quieted
// before it is stored. Verified in the function lab (tests/lab/ZLNKOBJ_vf000.cpp).
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf000(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x004552B0, self);
    float v[3];                                                       // the original's frame has exactly 12 bytes here (esp+4..esp+0xF)
    h2::callThis<uint32_t>(0x005BCC30, rdp(self, 8), v);
    double st = v[0];                                                 // FLD [v0]
    if (st < static_cast<double>(v[1])) st = v[1];                    // FCOMP [v1]; AH&5 == 1 only for "less"
    if (st < static_cast<double>(v[2])) st = v[2];                    // FCOM [v2]
    const float m = static_cast<float>(st);                           // FST x3
    v[0] = m;
    v[1] = m;
    v[2] = m;
    double r = st * st;                                               // FLD ST0; FMULP
    r = r * 3.0;                                                      // FMUL float [0x63B87C] = 3.0f
    r = std::sqrt(r);                                                 // FSQRT
    r = r + 1.0;                                                      // FADD float [0x63B7E8] = 1.0f
    const float radius = static_cast<float>(r);                       // FSTP float [esp]
    h2::callThis<uint32_t>(0x005BBCC0, rdp(self, 8), radius);
    return h2::callThis<uint32_t>(0x005BA9B0, rdp(self, 8), v);
}

} // namespace h2::impl
