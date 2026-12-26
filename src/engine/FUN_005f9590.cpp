// FUN_005f9590 -- 0x005F9590 -- initialise a handle pool (0x7FF entries of 8 bytes at this+0x10, a free list threaded through the second dword of every entry).
//
//   uint32_t __thiscall FUN_005f9590(void* this);    // plain RET, no stack argument (callers 0x005F9583, 0x005EDFEA: `lea ecx,[..+0x852] ; call`, EAX unused there)
//
//   layout: this[0] = number of live entries, this[1] = index of the first free entry, entry i = { data at +0x8+8i, next/flags at +0xC+8i }
//   this[1] = 1; this[0] = 0;
//   for (k = 2; k <= 0x7FF; ++k) entry(k-1).next = k | 0x80000000;       // entry 1..0x7FE point at the following one (high bit = free)
//   entry(0x7FF).next = 0;                                               // [this + 0x7FF*8 + 0xC]
//   return 0x7FF;                                                        // EAX = the loop counter (`mov eax,1 ; inc eax ...`), all of EAX
//
// The `jl` loop runs for k = 2..0x7FF (the compare is after the store and the increment is at the top): entry 0x7FE gets 0x800007FF. EDX and ESI are scratch (ESI is saved).
// Verified in the function lab (tests/lab/FUN_005f9590.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f9590(void* self, void* /*edx*/) {
    uint32_t k = 1;
    h2::wr<uint32_t>(self, 4, k);
    h2::wr<uint32_t>(self, 0, 0u);
    uintptr_t off = 0x14;
    do {
        ++k;
        h2::wr<uint32_t>(self, off, k | 0x80000000u);
        off += 8;
    } while (static_cast<int32_t>(k) < 0x7FF);
    h2::wr<uint32_t>(self, static_cast<uintptr_t>(k) * 8 + 0xC, 0u);
    return k;
}

} // namespace h2::impl
