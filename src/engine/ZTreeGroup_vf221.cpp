// ZTreeGroup::vf221 -- 0x005C8DB0 -- [x87] convert two points to integer cell coordinates of the tree, fill the query record `out`, and start the query 0x005C85C0.
//
//   uint32_t __thiscall ZTreeGroup_vf221(ZTreeGroup* this, void* out, const float* p0, const float* p1);    // RET 0xC; EAX = the result of the 0x005C85C0 call
//
// cell(p, i) = _ftol( (p[i] - this->origin[i]) * this->0x10 + 32768.0f )       origin = floats at this+0x4, +0x8, +0xC;  32768.0f is the dword at 0x0065F638
//   Evaluated at x87 precision in the original's order: ((p - origin) * scale) + 32768. _ftol (0x005A145C) truncates toward zero to a 64-bit integer (fistp) and
//   returns its low dword in EAX; NaN, +-infinity and |value| >= 2^63 give the "integer indefinite" 0x80000000'00000000, i.e. EAX = 0. It is reproduced here in C++
//   (ftolLow) and compared against the real routine in the lab.
// x0,y0,z0 = cell(p0, 0..2);  x1,y1,z1 = cell(p1, 0..2)              (p0 is the 2nd stack argument, p1 the 3rd; the original evaluates x0,y0,z0,x1,y1,z1 in that order)
// out->0x0C = this->0x14 + 0x14;                                      (this->0x14 = pointer to the packed tree data)
// out->0x10 = *(uint32_t*)this->0x14 + this->0x14                     (this->0x14 is READ AGAIN after the store above, as the original does)
// out->0x14 = x0;  out->0x18 = y0;  out->0x28 = z1 + 1;
// ecx = out->0x0C                                                     (re-read after those stores)
// out->0x1C = z0;  out->0x20 = x1 + 1;  out->0x24 = y1 + 1;
// return callThis(0x005C85C0, ecx, out, 0, 0x8000, 0x8000, 0x8000);   // __thiscall, RET 20; the last instruction before the RET, so its EAX is the function's EAX
//
// The six temporaries of the original live in registers / private stack slots (no address of a local is passed to any callee). The stores to `out` keep the
// original's order (they matter when `out` overlaps `this`). The x87 stack is empty on entry and exit. Verified in the function lab (tests/lab/ZTreeGroup_vf221.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// _ftol (0x005A145C): truncate toward zero to a 64-bit integer, return the low 32 bits; NaN / infinity / out of the int64 range -> 0x8000000000000000 -> low dword 0.
inline uint32_t ZTreeGroup_vf221_ftolLow(double v) {
    if (!(v > -9223372036854775808.0 && v < 9223372036854775808.0)) return 0u;
    return static_cast<uint32_t>(static_cast<int64_t>(v));
}
// ((p[poff] - this[boff]) * this[0x10]) + 32768.0f, every operand a float loaded exactly, every operation in the x87 register (here: double) in the original's order
inline double ZTreeGroup_vf221_cell(const void* p, uintptr_t poff, const void* self, uintptr_t boff) {
    return (static_cast<double>(rd<float>(p, poff)) - static_cast<double>(rd<float>(self, boff))) * static_cast<double>(rd<float>(self, 0x10))
           + static_cast<double>(rd<float>(reinterpret_cast<const void*>(static_cast<uintptr_t>(0x0065F638)), 0));
}
} // namespace

uint32_t __fastcall ZTreeGroup_vf221(void* self, void* /*edx*/, void* out, const void* p0, const void* p1) {
    const uint32_t x0 = ZTreeGroup_vf221_ftolLow(ZTreeGroup_vf221_cell(p0, 0, self, 4));
    const uint32_t y0 = ZTreeGroup_vf221_ftolLow(ZTreeGroup_vf221_cell(p0, 4, self, 8));
    const uint32_t z0 = ZTreeGroup_vf221_ftolLow(ZTreeGroup_vf221_cell(p0, 8, self, 0xC));
    const uint32_t x1 = ZTreeGroup_vf221_ftolLow(ZTreeGroup_vf221_cell(p1, 0, self, 4));
    const uint32_t y1 = ZTreeGroup_vf221_ftolLow(ZTreeGroup_vf221_cell(p1, 4, self, 8));
    const uint32_t z1 = ZTreeGroup_vf221_ftolLow(ZTreeGroup_vf221_cell(p1, 8, self, 0xC));
    wr<uint32_t>(out, 0xC, rd<uint32_t>(self, 0x14) + 0x14u);
    const uint32_t tree = rd<uint32_t>(self, 0x14);                          // read again after the store
    wr<uint32_t>(out, 0x10, rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(tree)), 0) + tree);
    wr<uint32_t>(out, 0x14, x0);
    wr<uint32_t>(out, 0x18, y0);
    wr<uint32_t>(out, 0x28, z1 + 1u);
    const uint32_t ecx = rd<uint32_t>(out, 0xC);                             // read again after the stores
    wr<uint32_t>(out, 0x1C, z0);
    wr<uint32_t>(out, 0x20, x1 + 1u);
    wr<uint32_t>(out, 0x24, y1 + 1u);
    return h2::callThis<uint32_t>(0x005C85C0, reinterpret_cast<const void*>(static_cast<uintptr_t>(ecx)), out, 0u, 0x8000u, 0x8000u, 0x8000u);
}

} // namespace h2::impl
