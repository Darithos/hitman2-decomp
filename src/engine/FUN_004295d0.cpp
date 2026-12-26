// FUN_004295d0 -- 0x004295D0 (35 bytes) -- geombuffer (guess from the tracked row before it): vtable method (the dword 0x0063F5EC of the table 0x0063F598):
// return an element to a free list: push its 32-byte index (p - base) >> 5 onto a WORD stack.
//
//   uint32_t __thiscall FUN_004295d0(void* this, void* p);         // RET 4; ECX read (`mov edx,[ecx+0x59]`) only on the p != 0 path: a method
//
//   if (p == 0) return 0 ;                            // EAX = p = 0
//   n = [this+0x59] - 1 ;  v = (int)(p - [this+0x51]) >> 5 (SAR) ;  [this+0x59] = n ;  ((uint16_t*)[this+0x55])[n] = (uint16_t)v ;  return v ;
// EAX AT THE RET: p (0) on the early path, else the full 32-bit arithmetic shift result (`sub eax,esi ; sar eax,5`). Unaligned fields +0x51 / +0x55 / +0x59.
// Memory order as the original: read +0x59, read +0x51, write +0x59, read +0x55, write the word.
// Referenced only by the table slot (no direct caller). No globals.
// Verified in the function lab (tests/lab/FUN_004295d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004295d0(void* self, void* /*edx*/, uint32_t p) {
    if (p == 0u) return 0u;
    const uint32_t n = h2::rd<uint32_t>(self, 0x59) - 1u;
    const uint32_t base = h2::rd<uint32_t>(self, 0x51);
    const uint32_t v = static_cast<uint32_t>(static_cast<int32_t>(p - base) >> 5);
    h2::wr<uint32_t>(self, 0x59, n);
    void* const arr = h2::rdp(self, 0x55);
    h2::wr<uint16_t>(arr, n * 2u, static_cast<uint16_t>(v));
    return v;
}

} // namespace h2::impl
