// FUN_005b9c00 -- 0x005B9C00 -- iozip.cpp: for each of four dwords v[i] (at a+4i) compute the number of trailing zero bits (stored at a+0x10+4i) and, for the part above the lowest set bit,
// 8 - (bit length of that value) (stored at a+0x20+4i; default 8).
//
//   uint32_t __stdcall FUN_005b9c00(uint32_t* a);      // RET 4, ECX is overwritten before it is read (stdcall; written __fastcall(ecx, edx, a)); EAX = 0 on every path
//
//   for i in 0..3 : v = [a+4i] ; [a+0x10+4i] = 0 ; [a+0x20+4i] = 8 ;
//       if (v == 0) continue ;
//       while (true) {
//           if (v & 1) { e = 8 ; do { v >>= 1 ; --e ; } while (v != 0) ; [a+0x20+4i] = e ; break ; }
//           [a+0x10+4i] += 1 ; v >>= 1 ; if (v == 0) break ;
//       }
//
// EAX at the ret is the last value of v of the fourth round, which is always 0 (every path ends with v == 0), so the function returns 0.
// pad 0x005B9C0D (3 bytes `lea ecx,[ecx]`, alignment filler before the loop label 0x005B9C10, executed once, no effect): not reproduced.
// Verified in the function lab (tests/lab/FUN_005b9c00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b9c00(void* /*ecx*/, void* /*edx*/, void* a) {
    for (uint32_t i = 0; i < 4; ++i) {
        const uint32_t o = 4 * i;
        uint32_t v = h2::rd<uint32_t>(a, o);
        h2::wr<uint32_t>(a, 0x10 + o, 0u);
        h2::wr<uint32_t>(a, 0x20 + o, 8u);
        if (v == 0) continue;
        for (;;) {
            if (v & 1u) {
                uint32_t e = 8;
                do {
                    v >>= 1;
                    --e;
                } while (v != 0);
                h2::wr<uint32_t>(a, 0x20 + o, e);
                break;
            }
            const uint32_t cnt = h2::rd<uint32_t>(a, 0x10 + o) + 1;
            v >>= 1;
            h2::wr<uint32_t>(a, 0x10 + o, cnt);
            if (v == 0) break;
        }
    }
    return 0u;
}

} // namespace h2::impl
