// FUN_00461d60 -- 0x00461D60 -- zactionarbiter.cpp, method that appends a 20-byte record (kind 0, three arguments, one zero) to the table at this+0x1B3 and bumps the counter this+0x6B3.
//
//   uint32_t __thiscall FUN_00461d60(void* this, uint32_t a, uint32_t b, uint32_t c);     // RET 0xC
//
//   n = this[0x6B3];  if (n >= 0x40) return n;                        // signed compare (`jge`), the table has 64 entries of 20 bytes at this+0x1B3
//   e = this + 0x1B3 + 20*n;  e[0] = 0;  e[4] = a;  e[8] = b;  e[0x10] = c;  e[0xC] = 0;  this[0x6B3] = n + 1;      // `inc dword ptr [this+0x6B3]`
//   return 5*n;                                                      // EAX = n + n*4 of the LAST reload (`lea eax,[eax+eax*4]`); the last EAX write is that lea
//
// EAX: n (full dword) when the table is full, otherwise 5*n. The counter is re-read from memory before every store group like the original (no store can reach this+0x6B3 for n in -?..63:
// the last entry ends at this+0x6B3). Callers: thiscall confirmed by the asm (ECX read first, RET 0xC, stack arguments [esp+8..0x10] after the pushed ESI). Size 110.
// Verified in the function lab (tests/lab/FUN_00461d60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00461d60(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c) {
    int n = h2::rd<int>(self, 0x6B3);
    if (n >= 0x40) return static_cast<uint32_t>(n);
    h2::wr<uint32_t>(self, 0x1B3 + 20 * static_cast<uint32_t>(n), 0u);
    n = h2::rd<int>(self, 0x6B3);
    h2::wr<uint32_t>(self, 0x1B7 + 20 * static_cast<uint32_t>(n), a);
    n = h2::rd<int>(self, 0x6B3);
    h2::wr<uint32_t>(self, 0x1BB + 20 * static_cast<uint32_t>(n), b);
    n = h2::rd<int>(self, 0x6B3);
    h2::wr<uint32_t>(self, 0x1C3 + 20 * static_cast<uint32_t>(n), c);
    n = h2::rd<int>(self, 0x6B3);
    h2::wr<uint32_t>(self, 0x1BF + 20 * static_cast<uint32_t>(n), 0u);
    h2::wr<int>(self, 0x6B3, h2::rd<int>(self, 0x6B3) + 1);
    return 5u * static_cast<uint32_t>(n);
}

} // namespace h2::impl
