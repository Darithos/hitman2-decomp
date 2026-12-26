// FUN_00556c60 -- 0x00556C60 (49 bytes) -- saveloadmenups2: a qsort comparator of two signed 64-bit values, DESCENDING (`push 0x00556C60` at 0x00556F88 before
// a call to the CRT sort 0x005A23B4, `add esp,0x10` after it).
//
//   int32_t __cdecl FUN_00556c60(const int64_t* a, const int64_t* b);   // plain RET; ECX / EDX are written before they are read
//
// The original subtracts b from a (`sub ; sbb`) and branches on the flags of the high dword:
//   d = a - b (64-bit, wrapping) ; hi = high dword of d ; SF / OF = sign / signed overflow of the high-dword subtraction (with borrow)
//   if (hi >= 0) { if (hi != 0 && !OF) return -1 ; if (lo != 0) return -1 ; }      // `js` / `jg` / `test eax,eax ; jbe`
//   if (hi > 0) return 0 ; if (hi < 0) return 1 ; return 0 ;                         // `test ecx,ecx ; jg / jl`, then `test eax,eax ; jae` (always taken)
// EAX: all of it on every path (`or eax,-1`, `mov eax,1`, `xor eax,eax`). The flag logic is reproduced as is (OF included), not as a plain 64-bit compare.
// No globals, no calls. Verified in the function lab (tests/lab/FUN_00556c60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __cdecl FUN_00556c60(const void* a, const void* b) {
    const uint32_t alo = h2::rd<uint32_t>(a, 0), ahi = h2::rd<uint32_t>(a, 4);
    const uint32_t blo = h2::rd<uint32_t>(b, 0), bhi = h2::rd<uint32_t>(b, 4);
    const uint32_t lo = alo - blo;
    const uint32_t borrow = alo < blo ? 1u : 0u;
    const int32_t hi = static_cast<int32_t>(ahi - bhi - borrow);
    const int64_t exact = static_cast<int64_t>(static_cast<int32_t>(ahi)) - static_cast<int64_t>(static_cast<int32_t>(bhi)) - borrow;
    const bool of = exact != static_cast<int64_t>(hi);
    if (hi >= 0) {
        if (hi != 0 && !of) return 0xFFFFFFFFu;
        if (lo != 0) return 0xFFFFFFFFu;
    }
    if (hi > 0) return 0u;
    if (hi < 0) return 1u;
    return 0u;
}

} // namespace h2::impl
