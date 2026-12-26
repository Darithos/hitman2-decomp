// ZPICOBJ vtable slot 133 -- 0x0044B6B0 -- fetch the 2x2 neighbourhood of samples at (x, row) from a byte image into four byte outputs.
//
//   uint32_t __thiscall ZPICOBJ_vf133(ZPICOBJ* this, const uint8_t* image, int32_t x, int32_t row, int32_t pitch, uint8_t* o0, uint8_t* o1, uint8_t* o2, uint8_t* o3);   // RET 0x20
//
// RETURNS (EAX at the ret, callers may use it): the sample pointer p with its LOW BYTE replaced by the last value stored (the one written to *o3):
// the original keeps p in EAX and finishes with `MOV AL,<last sample>` (after the shift / mask), so EAX = (p & 0xFFFFFF00) | *o3-value. The last sample is
// READ after the first three output stores (outputs may alias the image), then stored to o3. The incoming EAX is never used (every path loads EAX
// before it is read), so no entryEax is needed.
//
// If the byte at this->+0x2E is 0 (8-bit samples):  p = image + x + row * pitch;  o0 = p[0], o1 = p[1], o2 = p[pitch], o3 = p[pitch + 1].
// Otherwise (4-bit samples, two per byte, pitch counted in samples; c = pitch >> 1 bytes per row):  p = image + (x >> 1) + row * c;
//   x odd:  o0 = p[0] & 15, o1 = p[1] >> 4, o2 = p[c] & 15, o3 = p[c + 1] >> 4;     x even: o0 = p[0] >> 4, o1 = p[0] & 15, o2 = p[c] >> 4, o3 = p[c] & 15.
// The memory accesses happen in exactly the order above (including the second read of p[0] / p[c] in the even case after the first output store), so
// outputs that overlap the image behave as in the original. Verified in the function lab (tests/lab/ZPICOBJ_vf133.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPICOBJ_vf133(void* self, void* /*edx*/, const void* image, int32_t x, int32_t row, int32_t pitch, void* o0, void* o1, void* o2, void* o3) {
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(image));
    uint32_t p;                                                      // the original's EAX: the sample pointer, low byte replaced by the last sample at the end
    uint8_t al;                                                      // the original's AL at the ret = the value stored to *o3
    if (rd<uint8_t>(self, 0x2E) != 0) {
        const int32_t c = pitch >> 1;
        p = base + static_cast<uint32_t>(x >> 1) + static_cast<uint32_t>(row) * static_cast<uint32_t>(c);
        const uint8_t* q = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(p));
        if (x & 1) {
            wr<uint8_t>(o0, 0, rd<uint8_t>(q, 0) & 0x0F);
            wr<uint8_t>(o1, 0, static_cast<uint8_t>(rd<uint8_t>(q, 1) >> 4));
            wr<uint8_t>(o2, 0, rd<uint8_t>(q + c, 0) & 0x0F);
            al = static_cast<uint8_t>(rd<uint8_t>(q + c, 1) >> 4);
        } else {
            wr<uint8_t>(o0, 0, static_cast<uint8_t>(rd<uint8_t>(q, 0) >> 4));
            wr<uint8_t>(o1, 0, rd<uint8_t>(q, 0) & 0x0F);
            wr<uint8_t>(o2, 0, static_cast<uint8_t>(rd<uint8_t>(q + c, 0) >> 4));
            al = static_cast<uint8_t>(rd<uint8_t>(q + c, 0) & 0x0F);
        }
    } else {
        p = base + static_cast<uint32_t>(x) + static_cast<uint32_t>(row) * static_cast<uint32_t>(pitch);
        const uint8_t* q = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(p));
        wr<uint8_t>(o0, 0, rd<uint8_t>(q, 0));
        wr<uint8_t>(o1, 0, rd<uint8_t>(q, 1));
        wr<uint8_t>(o2, 0, rd<uint8_t>(q + pitch, 0));
        al = rd<uint8_t>(q + pitch, 1);
    }
    wr<uint8_t>(o3, 0, al);
    return (p & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
