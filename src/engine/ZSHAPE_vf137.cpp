// ZSHAPE vtable slot 137 -- 0x00451620 -- like slot 136 but for the END of the point's segment: (index + 1) / (count - 1), or 0.0 when the pointer is not one of the points.
//
//   double __thiscall ZSHAPE_vf137(ZSHAPE* this, const void* point);      // RET 4; result in ST0
//
// n = *callThis(0x0044F750, this);   pts = callThis(0x0044F730, this);       // count first, then the point array (0x24 bytes per point)
// for (i = 0; i != n; ++i, pts += 0x24) if (point == pts) return (double)(i + 1) / (n - 1);   // FILD (i+1) ; FIDIV (n-1): x87 at the live precision control
// return 0.0;                                                                // also n == 0 (no loop); n == 1 gives 1 / 0 = +infinity
//
// The original leaves the quotient in ST0 at the precision-control rounding (the game runs 24-bit). It is returned as a `double` produced by the same
// FILD / FIDIV in an __asm block (lossless at 24 and 53 bits), so callers see the same bits as with the original.
// Verified in the function lab (tests/lab/ZSHAPE_vf137.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

double __fastcall ZSHAPE_vf137(void* self, void* /*edx*/, const void* point) {
    const uint32_t cntp = h2::callThis<uint32_t>(0x0044F750, self);
    const int32_t n = rd<int32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(cntp)), 0);
    uint32_t cur = h2::callThis<uint32_t>(0x0044F730, self);
    const uint32_t want = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(point));
    if (n != 0) {
        int32_t i = 0;
        do {
            if (want == cur) {
                const int32_t ip1 = i + 1;
                const int32_t nm1 = static_cast<int32_t>(static_cast<uint32_t>(n) - 1u);
                double r;
                __asm {
                    fild  dword ptr [ip1]
                    fidiv dword ptr [nm1]
                    fstp  qword ptr [r]
                }
                return r;
            }
            cur += 0x24u;
            ++i;
        } while (i != n);
    }
    return 0.0;
}

} // namespace h2::impl
