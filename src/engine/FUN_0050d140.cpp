// FUN_0050d140 -- 0x0050D140 -- copy-construct a range of dwords into raw storage (std::uninitialized_copy for DWORD): for each element of [first, last) store it at the destination, skipping
// the store while the destination pointer is exactly 0, and return the destination end. Called from 14+ std::vector<DWORD> instantiations (FUN_00563F70 0x00563FDD, FUN_0058A480 0x0058A4DD,
// ... `xor edx,edx ; xor ecx,ecx ; call` or `mov ecx,<first> ; mov edx,<last>`; the two pushed arguments are `dst` and one more that is never read).
//
//   uint32_t __fastcall FUN_0050d140(uint32_t first /*ECX*/, uint32_t last /*EDX*/, uint32_t dst, uint32_t /*unused*/);     // RET 8: ECX, EDX and TWO stack arguments (only the first is read)
//
//   p = dst;                                               // mov eax,[esp+4]
//   if (first == last) return p;                           // cmp ecx,edx ; jz  (EAX = dst)
//   do { if (p != 0) *(uint32_t*)p = *(uint32_t*)first;    // test eax,eax ; jz skip ; mov esi,[ecx] ; mov [eax],esi   (read then write, per element, in this order)
//        first += 4; p += 4; } while (first != last);      // add ecx,4 ; add eax,4 ; cmp ecx,edx ; jnz
//   return p;                                              // EAX = the destination end
//
// The loop ends only when `first` reaches `last` EXACTLY (a byte difference that is not a multiple of 4, or first > last, loops until it crashes: same here). The null test is per
// iteration on the advancing pointer. The padding `lea esp,[esp]` at 0x0050D149 is part of the function body (the loop head is 16-byte aligned) and is executed once.
// EAX is written in full on every path. Verified in the function lab (tests/lab/FUN_0050d140.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0050d140(uint32_t first, uint32_t last, uint32_t dst, uint32_t /*unused*/) {
    uint32_t p = dst;
    if (first == last) return p;
    do {
        if (p != 0u) {
            const uint32_t v = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(first)), 0);
            h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0, v);
        }
        first += 4u;
        p += 4u;
    } while (first != last);
    return p;
}

} // namespace h2::impl
