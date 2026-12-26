// FUN_005dd350 -- 0x005DD350 -- scriptengine.cpp: compare two byte ranges [a, b) and [p1, p2) like a string compare: memcmp-style compare of the common length, then the length order.
//
//   int32_t __fastcall FUN_005dd350(const char* a /*ECX*/, const char* b /*EDX*/, const char* p1, const char* p2);   // TRUE REGISTER CONVENTION: ECX and EDX are inputs (`sub edx,ecx`
//                                                                                                               //   reads both first), two stack arguments, RET 8 (callers 0x005DE148, 0x005DE3A4 ...)
//
//   l1 = b - a ;  l2 = p2 - p1 ;  n = (l2 < l1) ? l2 : l1 ;                     // signed compares (`jl`)
//   r = 0x006191A0(a, p1, n) ;                                                   // __cdecl (RET 0, `add esp,0xC`): the caller's three pushes are n, p1, a (a pushed last)
//   if (r != 0) return r ;
//   if (l1 < l2) return -1 ;                                                      // `or eax,-1`
//   return (l1 > l2) ? 1 : 0 ;                                                    // `xor eax,eax ; setg al`: all of EAX
//
// Verified in the function lab (tests/lab/FUN_005dd350.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dd350(uint32_t a, uint32_t b, uint32_t p1, uint32_t p2) {
    const int32_t l1 = static_cast<int32_t>(b - a);
    const int32_t l2 = static_cast<int32_t>(p2 - p1);
    const int32_t n = (l2 < l1) ? l2 : l1;
    const uint32_t r = h2::callCdecl<uint32_t>(0x006191A0, a, p1, static_cast<uint32_t>(n));
    if (r != 0u) return r;
    if (l1 < l2) return 0xFFFFFFFFu;
    return (l1 > l2) ? 1u : 0u;
}

} // namespace h2::impl
