// FUN_005de070 -- 0x005DE070 -- scriptengine.cpp: three-way compare of two byte ranges ({begin,end} pairs): memcmp over the shorter length, then the lengths.
//
//   uint32_t __fastcall FUN_005de070(const void* a /*ECX*/, const void* b /*EDX*/);      // true register convention, plain RET, no stack arguments
//
//   la = [a+4]-[a], lb = [b+4]-[b];  n = (lb < la) ? lb : la (signed);  r = 0x006191A0([a], [b], n);        // memcmp: __cdecl, 3 arguments (caller does `add esp,0xC`)
//   r != 0:            less = (int)r < 0;      EAX = (r & 0xFFFFFF00) | less        (`xor edx,edx; setl dl; mov al,dl` keeps r's upper 24 bits)
//   r == 0, la < lb:   EAX = 0xFFFFFF01        (`or eax,-1` then the same `setl dl ; mov al,dl`: less = 1)
//   r == 0, la >= lb:  EAX = 0                 (`xor eax,eax; setg al` then less = 0)
//   ECX and EDX are inputs (read before written: the asm reads [EDX] first and [ECX] second); EAX is written on every path, so no entryEax.
//
// Verified in the function lab (tests/lab/FUN_005de070.cpp, memcmp 0x006191A0 mocked at site 0x005DE09D). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005de070(void* a, void* b) {
    const uint32_t pb = h2::rd<uint32_t>(b, 0);
    const uint32_t pa = h2::rd<uint32_t>(a, 0);
    const int32_t la = static_cast<int32_t>(h2::rd<uint32_t>(a, 4) - pa);
    const int32_t lb = static_cast<int32_t>(h2::rd<uint32_t>(b, 4) - pb);
    const int32_t n = (lb < la) ? lb : la;
    const uint32_t r = h2::callCdecl<uint32_t>(0x006191A0, pa, pb, static_cast<uint32_t>(n));
    if (r != 0) return (r & 0xFFFFFF00u) | ((static_cast<int32_t>(r) < 0) ? 1u : 0u);
    if (la < lb) return 0xFFFFFF01u;
    return 0u;
}

} // namespace h2::impl
