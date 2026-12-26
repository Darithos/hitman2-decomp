// ZPICOBJ::vf129 -- 0x0044BA00 -- map a vector through vf36, rescale x and y into 0..1 by the extents at this->0x8 + 0x40 / 0x44, and pass it to vf128.
//
//   uint32_t __thiscall ZPICOBJ_vf129(ZPICOBJ* this, const void* v, uint32_t a2);                      // RET 8; RETURNS the result of the vf128 call (callers use it)
//
// local = {v[0], v[1], v[2]} (raw dwords);  this.vf36(&local);                                          // the callee may rewrite it; its result is not used
// a = this->0x8->0x40;  b = this->0x8->0x44;                                                          // read after the call
// local[0] = float((local[0] + a) / (a + a));  local[1] = float((local[1] + b) / (b + b));
// return this.vf128(&local, a2);                                                                      // the x87 code writes no EAX: EAX is the vf128 result
// (local: a 12-byte local of the original, only its address is passed; x87 arithmetic in double, rounded to float on the stores.) Verified in the
// function lab (tests/lab/ZPICOBJ_vf129.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPICOBJ_vf129(void* self, void* /*edx*/, const void* v, uint32_t a2) {
    uint32_t local[3];
    local[0] = rd<uint32_t>(v, 0);
    local[1] = rd<uint32_t>(v, 4);
    local[2] = rd<uint32_t>(v, 8);
    h2::vcall<void>(self, 36, &local[0]);
    const void* const o = rdp(self, 0x8);
    const double a = static_cast<double>(rd<float>(o, 0x40));
    const double x = static_cast<double>(rd<float>(&local[0], 0));
    wr<float>(&local[0], 0, static_cast<float>((x + a) / (a + a)));
    const double b = static_cast<double>(rd<float>(o, 0x44));
    const double y = static_cast<double>(rd<float>(&local[0], 4));
    wr<float>(&local[0], 4, static_cast<float>((y + b) / (b + b)));
    return h2::vcall<uint32_t>(self, 128, &local[0], a2);
}

} // namespace h2::impl
