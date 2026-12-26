// FUN_005ca220 -- 0x005CA220 -- zanimfile.cpp: look up element `index` of a packed table of an animation file and return (element + this[0x0C]).
//
//   uint32_t __thiscall FUN_005ca220(void* this, int index);      // RET 4; EAX = the sum (every path writes all of EAX: `xor eax,eax` or the final add)
//
// hdr = this[4];  f = hdr[4];
// if ((int)f < 0) t = (f & 0x40000000) ? hdr + hdr[0x10]*4 + 0x14 : hdr + 0x10;   else t = 0;     // the non-negative case dereferences t = 0 (a null read, the original crashes there: kept)
// if (!(t[0] > index))  return 0;                                       // signed compare (jg)
// k = t[1] & 0xC0000000;
// if (k == 0x40000000 || k == 0x80000000 || k == 0xC0000000) return *(uint32_t*)((t + t[2]) + index*4) + this[0x0C];
// return *(uint32_t*)((t + 8) + index*4) + this[0x0C];
// Verified in the function lab (tests/lab/FUN_005ca220.cpp) except the t = 0 path: page 0 cannot be mapped in the lab, so that path (+0x20 `xor edx,edx` and the faulting read behind it) is not driven.
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ca220(void* self, void* /*edx*/, int32_t index) {
    const uint32_t hdr = h2::rd<uint32_t>(self, 4);
    const uint32_t f = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(hdr)), 4);
    uint32_t t;
    if (static_cast<int32_t>(f) >= 0) {
        t = 0u;
    } else if ((f & 0x40000000u) != 0) {
        t = hdr + h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(hdr)), 0x10) * 4u + 0x14u;
    } else {
        t = hdr + 0x10u;
    }
    void* const tp = reinterpret_cast<void*>(static_cast<uintptr_t>(t));
    if (!(static_cast<int32_t>(h2::rd<uint32_t>(tp, 0)) > index)) return 0u;
    const uint32_t k = h2::rd<uint32_t>(tp, 4) & 0xC0000000u;
    uint32_t elem;
    if (k == 0x40000000u || k == 0x80000000u || k == 0xC0000000u) {
        const uint32_t base = h2::rd<uint32_t>(tp, 8) + t;
        elem = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(base + static_cast<uint32_t>(index) * 4u)), 0);
    } else {
        elem = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(t + 8u + static_cast<uint32_t>(index) * 4u)), 0);
    }
    return elem + h2::rd<uint32_t>(self, 0x0C);
}

} // namespace h2::impl
