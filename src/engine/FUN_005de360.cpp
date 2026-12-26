// FUN_005de360 -- 0x005DE360 -- allocate n nodes of 0x1D bytes: operator_new(n * 0x1D), 0 when n == 0.
//
//   uint32_t __stdcall-shaped FUN_005de360(<ECX ignored>, uint32_t n);     // RET 4; never reads ECX or EDX (callers still load ECX = the container, it is dead)
//
//   if (n == 0) return 0;                          // `mov eax,[esp+4] ; test ; jnz ; ret 4`: EAX = 0 (the loaded n)
//   return 0x005C9380(n * 0x1D);                   // `imul eax,eax,0x1D ; mov [esp+4],eax ; jmp 0x005C9380`: tail jump to the allocator, __stdcall (RET 4), which starts with
//                                                  //   `mov eax,[0x6643CC]`: its EAX does not depend on the EAX it is entered with; 32-bit wrap-around product
//
// Callers (direct): 0x005DE17B (`push 1 ; mov ecx,ebx ; call`), 0x005DE409, 0x005DE490, 0x005E2F1B, 0x005E30E9, 0x005E3170, 0x005E613B, 0x005E6309, 0x005E6390.
// Verified in the function lab (tests/lab/FUN_005de360.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005de360(void* /*ecx*/, void* /*edx*/, uint32_t n) {
    if (n == 0u) return 0u;
    return h2::callStd<uint32_t>(0x005C9380, n * 0x1Du);
}

} // namespace h2::impl
