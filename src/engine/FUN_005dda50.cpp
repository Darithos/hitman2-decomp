// FUN_005dda50 -- 0x005DDA50 -- free `count` script elements of 29 bytes each: nothing for a zero count, else `0x005C93B0(p, count * 0x1D)` as a tail jump.
//
//   uint32_t __stdcall-like FUN_005dda50(void* /*ecx: never read*/, void* p, uint32_t count);   // RET 8 (callers 0x005DC3FB `push 1 ; push eax ; mov ecx,esi`, 0x005E4C6D, 0x005E4CCD); ECX is not an input
//
//   if (count == 0) return 0 ;                                    // `mov eax,[esp+8] ; test eax,eax ; jz ret 8`: EAX = 0 (all of EAX)
//   [esp+8] = count * 0x1D ; jmp 0x005C93B0 ;                      // a direct tail jump: the callee gets (p, count*0x1D) and pops the same 8 bytes; its result is ours
// EAX AT THE RET (R1, callee-EAX): 0x005C93B0 writes EAX first thing (`mov eax,[0x006643CC]`) and returns the allocator slot's / the CRT free's result (verified as FUN_005c93b0), so a plain call
// returns exactly the original's EAX. Verified in the function lab (tests/lab/FUN_005dda50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dda50(void* /*ecx*/, void* /*edx*/, uint32_t p, uint32_t count) {
    if (count == 0u) return 0u;
    return h2::callStd<uint32_t>(0x005C93B0, p, count * 0x1Du);
}

} // namespace h2::impl
