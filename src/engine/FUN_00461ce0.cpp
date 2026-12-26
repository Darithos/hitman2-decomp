// FUN_00461ce0 -- 0x00461CE0 -- zactionarbiter.cpp, method that appends a 20-byte record (kind 1, four arguments) to the table at this+0x1B3 and bumps the counter this+0x6B3 (the sibling
// of FUN_00461d60, which stores kind 0 and three arguments).
//
//   uint32_t __thiscall FUN_00461ce0(void* this, uint32_t a, uint32_t b, uint32_t c, uint32_t d);     // RET 0x10
//
//   n = this[0x6B3];  if (n >= 0x40) return n;                        // signed compare (`jge`), 64 entries of 20 bytes at this+0x1B3
//   e = this + 0x1B3 + 20*n;  e[0] = 1;  e[4] = a;  e[8] = b;  e[0x10] = d;  e[0xC] = c;  this[0x6B3] = n + 1;      // `inc dword ptr [this+0x6B3]`
//   return c;                                                        // the last EAX write is `mov eax,[esp+0xC]` = the third argument
//
// EAX: n (full dword) when the table is full, otherwise the third argument c. The counter is re-read before every store group like the original. Callers: thiscall confirmed by the asm (ECX read
// first, RET 0x10, stack arguments [esp+4..0x10]). Size 114. Verified in the function lab (tests/lab/FUN_00461ce0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00461ce0(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    int n = h2::rd<int>(self, 0x6B3);
    if (n >= 0x40) return static_cast<uint32_t>(n);
    h2::wr<uint32_t>(self, 0x1B3 + 20 * static_cast<uint32_t>(n), 1u);
    n = h2::rd<int>(self, 0x6B3);
    h2::wr<uint32_t>(self, 0x1B7 + 20 * static_cast<uint32_t>(n), a);
    n = h2::rd<int>(self, 0x6B3);
    h2::wr<uint32_t>(self, 0x1BB + 20 * static_cast<uint32_t>(n), b);
    n = h2::rd<int>(self, 0x6B3);
    h2::wr<uint32_t>(self, 0x1C3 + 20 * static_cast<uint32_t>(n), d);
    n = h2::rd<int>(self, 0x6B3);
    h2::wr<uint32_t>(self, 0x1BF + 20 * static_cast<uint32_t>(n), c);
    h2::wr<int>(self, 0x6B3, h2::rd<int>(self, 0x6B3) + 1);
    return c;
}

} // namespace h2::impl
