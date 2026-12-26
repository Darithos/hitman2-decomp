// FUN_005f9680 -- 0x005F9680 -- count the entries of a handle-pool chain starting at entry `first`.
//
//   uint32_t __thiscall FUN_005f9680(void* this, uint32_t first);   // RET 4 (caller 0x005F96CB: `push esi ; mov edi,ecx ; call`, ECX = pool); EAX = the count (all of EAX; 0 for an empty chain)
//
//   if (first == 0 || first == 0x80000000) return 0;
//   p = this + first*8 + 8;  if (p == 0) return 0;                  // 32-bit wrap-around is part of the arithmetic
//   n = 0;
//   do { next = p[1] (dword at +4); ++n;
//        p = (next == 0 || next == 0x80000000) ? 0 : this + next*8 + 8;
//   } while (p != 0);
//   return n;
//
// Reads memory only. (`lea ebx,[ebx]` is alignment padding that the original executes.) EDX is scratch.
// Verified in the function lab (tests/lab/FUN_005f9680.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f9680(void* self, void* /*edx*/, uint32_t first) {
    if (first == 0u || first == 0x80000000u) return 0u;
    const uintptr_t base = reinterpret_cast<uintptr_t>(self);
    uintptr_t p = base + static_cast<uintptr_t>(first) * 8 + 8;
    if (p == 0) return 0u;
    uint32_t n = 0;
    do {
        const uint32_t next = h2::rd<uint32_t>(reinterpret_cast<const void*>(p), 4);
        if (next == 0u || next == 0x80000000u) p = 0;
        else p = base + static_cast<uintptr_t>(next) * 8 + 8;
        ++n;
    } while (p != 0);
    return n;
}

} // namespace h2::impl
