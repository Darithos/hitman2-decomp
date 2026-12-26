// ZActionArbiter::vf141 -- 0x00462060 -- update every entry of the embedded collection at this+0x40 whose key dword matches src[0] with src's four payload dwords.
//
//   uint32_t __thiscall ZActionArbiter_vf141(ZActionArbiter* this, const void* src);                   // RET 4; 1 when at least one entry matched, else 0
//
// list = this + 0x40;  list.vf18(&cookie);  result = 0;
// for (n = list.vf21(&cookie); n; n = list.vf21(&cookie))
//     if (n[0] == src[0]) { n[2] = src[1];  n[3] = src[2];  n[4] = src[3];  n[5] = src[4];  result = 1; }          // dword indexes; read / write interleaved
// return result;
// (The original also computes two float3 temporaries from src and the entry whenever n[2] == src[1]; they are never used and are not reproduced. `cookie` is a
// 12-byte local of the original, only its address is passed.) Verified in the function lab (tests/lab/ZActionArbiter_vf141.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActionArbiter_vf141(void* self, void* /*edx*/, const void* src) {
    uint8_t* const list = static_cast<uint8_t*>(self) + 0x40;
    uint32_t result = 0;
    if (list != nullptr) {
        uint32_t cookie[3];
        h2::vcall<void>(list, 18, &cookie[0]);
        void* n = h2::vcall<void*>(list, 21, &cookie[0]);
        while (n != nullptr) {
            if (rd<uint32_t>(n, 0) == rd<uint32_t>(src, 0)) {
                wr<uint32_t>(n, 0x8, rd<uint32_t>(src, 0x4));
                wr<uint32_t>(n, 0xC, rd<uint32_t>(src, 0x8));
                wr<uint32_t>(n, 0x10, rd<uint32_t>(src, 0xC));
                wr<uint32_t>(n, 0x14, rd<uint32_t>(src, 0x10));
                result = 1;
            }
            n = h2::vcall<void*>(list, 21, &cookie[0]);
        }
    }
    return result;
}

} // namespace h2::impl
