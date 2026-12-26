// FUN_00428a40 -- 0x00428A40 -- geombuffer.cpp: walk a chain of interval nodes starting at `node` and test whether the value a1 lies inside one of the intervals (lo & ~7 <= a1 <= hi & ~7).
//
//   uint32_t __stdcall FUN_00428a40(uint32_t node, uint32_t a1, uint32_t a2);   // RET 0xC; ECX is overwritten first (`mov ecx,[esp+4]`), EDX is written before it is read: no register input;
//                                                                               // a2 (the third stack slot) is never read. Returns a bool in AL only: `entryEax` (see EAX)
//
//   node layout: byte [+8] = type t; t < 2: chain link only, [+0xC] = next node (followed when bit 0 is set, else the walk ends);
//                t >= 2: interval pairs (lo, hi) of dwords, t*4 bytes of pairs-area ending at node+0xC+t*4; the array starts at +0xC, or at +0x10 when bit 0 of t is set (+0xC is then
//                the next-node link, followed when the array is exhausted).
//   while (node != 0) {
//       t = [node+8] ;
//       if (t < 2) { if (!(t & 1)) return 0 ; node = [node+0xC] ; continue ; }
//       p = node + 0xC + (t & 1 ? 4 : 0) ; end = node + 0xC + t*4 ; if (p == 0) return 0 ;
//       for (;;) { lo = [p] & ~7 ; hi = [p+4] & ~7 ; p += 8 ;
//                  if (!(lo > a1) && !(a1 > hi)) return 1 ;               // unsigned `ja` / `jbe`
//                  if (p == end) break ; }                                // array exhausted: a pair is read at p (do-while), `p != end` ends the scan exactly
//       follow the chain: while (t & 1) { node = [node+0xC] ; if (!node) return 0 ; t = [node+8] ; if (t >= 2) goto next_array ; }  return 0 ;
//   }
//
// EAX: the original writes only AL at every RET (`xor al,al` / `mov al,1`); the upper 24 bits are the running EAX: the caller's EAX at entry, with AL replaced by `mov al,[ecx+8]`, or the pointer
// left by `lea eax,[ecx+0xc]` and the `add eax,4`s (the array pointer p). `entryEax` (the hook stub passes the caller's EAX in EDX): return (eax & 0xFFFFFF00) | result.
// Padding inside the size: pad 00428A4C(4 bytes, `lea esp,[esp]`, executed), pad 00428A8D(3, `lea ecx,[ecx]`, executed), pad 00428AAD(3, executed), not reproduced.
// Verified in the function lab (tests/lab/FUN_00428a40.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
inline const void* A40_P(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }
}

uint32_t __fastcall FUN_00428a40(void* /*ecx*/, uint32_t entryEax, uint32_t node, uint32_t a1, uint32_t /*a2*/) {
    uint32_t eax = entryEax;
    uint32_t ecx = node;
    uint32_t bl = 0;
    uint32_t edi = 0;
    if (ecx == 0u) return eax & 0xFFFFFF00u;
    // first loop: nodes of type < 2
    for (;;) {
        const uint8_t al = h2::rd<uint8_t>(A40_P(ecx), 8);
        eax = (eax & 0xFFFFFF00u) | al;
        if (al >= 2u) break;
        if ((al & 1u) == 0u) return eax & 0xFFFFFF00u;
        ecx = h2::rd<uint32_t>(A40_P(ecx), 0xC);
        if (ecx == 0u) return eax & 0xFFFFFF00u;
    }
    // ecx != 0 here (it was just dereferenced)
    bl = h2::rd<uint8_t>(A40_P(ecx), 8);
    eax = ecx + 0xCu;
    if ((bl & 1u) != 0u) eax += 4u;
    edi = ecx + bl * 4u + 0xCu;
    if (eax == 0u) return eax & 0xFFFFFF00u;
    for (;;) {
        uint32_t lo = h2::rd<uint32_t>(A40_P(eax), 0);
        uint32_t hi = h2::rd<uint32_t>(A40_P(eax), 4);
        eax += 4u;
        lo &= 0xFFFFFFF8u;
        eax += 4u;
        if (!(lo > a1)) {
            hi &= 0xFFFFFFF8u;
            if (a1 <= hi) return (eax & 0xFFFFFF00u) | 1u;
        }
        if (eax == edi) {
            for (;;) {
                if ((bl & 1u) == 0u) return eax & 0xFFFFFF00u;
                ecx = h2::rd<uint32_t>(A40_P(ecx), 0xC);
                if (ecx == 0u) return eax & 0xFFFFFF00u;
                bl = h2::rd<uint8_t>(A40_P(ecx), 8);
                if (bl >= 2u) break;
            }
            eax = ecx + 0xCu;
            if ((bl & 1u) != 0u) eax += 4u;
            edi = ecx + bl * 4u + 0xCu;
        }
        if (eax == 0u) return eax & 0xFFFFFF00u;
    }
}

} // namespace h2::impl
