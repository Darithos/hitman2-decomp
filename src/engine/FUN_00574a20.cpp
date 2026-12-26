// FUN_00574a20 -- 0x00574A20 -- comparator on two pointers-to-pointers-to-int (tracklnk_hm2_if.cpp): `**a < **b` (signed).
//
//   uint32_t __stdcall FUN_00574a20(int** a, int** b);   // RET 8, ECX not read (written first); EAX = (*b & 0xFFFFFF00) | (**a < **b)
//
//   p1 = *a; p2 = *b; v1 = *p1; v2 = *p2;       // reads in the original's order: [a], [b], [p1], [p2]
//   EAX = p2 (the pointer `mov eax,[edx]`), then `mov al,dl` replaces only AL by the 0/1 compare result (xor edx,edx ; cmp ecx,esi ; setl dl)
//   return (p2 & 0xFFFFFF00) | (v1 < v2);       // bits 8..31 of EAX are the pointer *b, NOT zero: callers that test all of EAX see them
//
// Verified in the function lab (tests/lab/FUN_00574a20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00574a20(void* /*ecx*/, void* /*edx*/, const void* a, const void* b) {
    const uint32_t p1 = h2::rd<uint32_t>(a, 0);
    const uint32_t p2 = h2::rd<uint32_t>(b, 0);
    const int32_t v1 = h2::rd<int32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p1)), 0);
    const int32_t v2 = h2::rd<int32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p2)), 0);
    return (p2 & 0xFFFFFF00u) | (v1 < v2 ? 1u : 0u);
}

} // namespace h2::impl
