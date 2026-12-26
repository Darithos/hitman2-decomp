// FUN_005bf820 -- 0x005BF820 -- zbasegeom: classify a geometry flag word into 0..3 (the word comes in ECX; a pure function of ECX).
//
//   uint32_t FUN_005bf820(uint32_t flags /*ECX*/);   // plain RET, no stack arguments; ECX is the only input (a __thiscall-shaped call with `this` = the flag word)
//
//   if (flags & 0x200000) { 0x200015 -> 3 ; 0x20001C -> 3 ; 0x200012 -> 3 ; else 1 }
//   else if (flags & 0x100000) 0
//   else ((~flags & 0x800000) | 0x1000000) >> 23   (= 2 or 3)
// EAX is fully written on every path. Plain C++ (no x87 / flags subtlety).
// Verified in the function lab (tests/lab/FUN_005bf820.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005bf820(uint32_t flags, void* /*edx*/) {
    if (flags & 0x200000u) {
        if (flags == 0x200015u) return 3u;
        if (flags == 0x20001Cu) return 3u;
        return (flags == 0x200012u) ? 3u : 1u;
    }
    if (flags & 0x100000u) return 0u;
    return ((~flags & 0x800000u) | 0x1000000u) >> 0x17;
}

} // namespace h2::impl
