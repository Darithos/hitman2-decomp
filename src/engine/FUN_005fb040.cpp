// FUN_005fb040 -- 0x005FB040 -- vtable slot 5 (0x006617F0) of the class with vtable 0x006617DC and slot 9 (0x00662288) of the class with vtable 0x00662264: clear the first byte of the flag field
// at +0x58 in each of the [this+0x17D] 0x5B-byte records and return how many were visited.
//
//   uint32_t __thiscall FUN_005fb040(void* this);                    // plain RET, no stack argument (vtable-only); EAX = the iteration count (0 when [this+0x17D] <= 0)
//
//   if ([this+0x17D] <= 0) return 0 ;                                // signed
//   p = this + 0x58 ;  i = 0 ;
//   do { [p] = 0 (byte) ; n = [this+0x17D] ; ++i ; p += 0x5B ; } while (i < n) ;       // n re-read every iteration, signed compare
//   return i ;                                                       // EAX = the counter
//
// Verified in the function lab (tests/lab/FUN_005fb040.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fb040(void* self, void* /*edx*/) {
    if (h2::rd<int32_t>(self, 0x17D) <= 0) return 0u;
    uint8_t* p = static_cast<uint8_t*>(self) + 0x58;
    int32_t i = 0;
    int32_t n;
    do {
        h2::wr<uint8_t>(p, 0, 0u);
        n = h2::rd<int32_t>(self, 0x17D);
        ++i;
        p += 0x5B;
    } while (i < n);
    return static_cast<uint32_t>(i);
}

} // namespace h2::impl
