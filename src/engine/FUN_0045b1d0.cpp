// FUN_0045b1d0 -- 0x0045B1D0 -- copy a 12-byte vector (three dwords): *(dst) = *(src) with dst in ECX and src in EDX.
//
//   uint32_t __fastcall FUN_0045b1d0(void* dst /*ECX*/, const void* src /*EDX*/);    // plain RET, no stack argument; a true register convention: ECX AND EDX are inputs
//
//   mov eax,[edx]    ; mov [ecx],eax
//   mov eax,[edx+4]  ; mov [ecx+4],eax
//   mov edx,[edx+8]  ; mov [ecx+8],edx
//   return [src+4];                                      // EAX at the ret = the SECOND dword (the last `mov eax,..`); read before the first store of dword 1, after the store of dword 0
//
// The order of the six accesses is the original's, so an overlapping dst/src (dst = src+4 ...) behaves the same. EAX is written in full, so no `entryEax`; callers (0x00468056, 0x0047CE32,
// 0x005BB6D8, 0x0045A805, 0x004830E8 ...) load `lea ecx,[dst] ; lea/mov edx,[src] ; call` and do not push anything (checked on five of the 24 call sites).
// Verified in the function lab (tests/lab/FUN_0045b1d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0045b1d0(void* dst, void* src) {
    h2::wr<uint32_t>(dst, 0, h2::rd<uint32_t>(src, 0));
    const uint32_t second = h2::rd<uint32_t>(src, 4);
    h2::wr<uint32_t>(dst, 4, second);
    const uint32_t third = h2::rd<uint32_t>(src, 8);
    h2::wr<uint32_t>(dst, 8, third);
    return second;
}

} // namespace h2::impl
