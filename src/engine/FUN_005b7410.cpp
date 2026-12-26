// FUN_005b7410 -- 0x005B7410 -- iozip.cpp: a virtual method of the iozip table 0x0065F4B8 (the census found its address in the dword 0x0065F4B8 itself = slot 0
// of that table; no direct caller): walks to the end of a chain of variable-length records of the header at [this+0x11] (unaligned) and returns its address.
//
//   uint32_t __thiscall FUN_005b7410(void* this);    // plain RET, no stack argument
//
//   p = [this+0x11];  f = [p+4];
//   if ((int32_t)f >= 0 || [p+0xC] == 0) return p;
//   q = (f & 0x40000000) ? p + [p+0x10]*4 + 0x14 : p + 0x10;          // the original's third arm (`xor eax,eax` at 0x005B743B, f >= 0) is dead: f < 0 here
//   for (n = [p+0xC]; n; --n) q += [q+4] & 0x3FFFFFFF;                // `dec ecx ; jne`: n iterations (n != 0)
//   return q;
//
// EAX: p or q, all 32 bits. pad 0x005B743F (1 byte `nop`, executed once before the loop) is not reproduced. Convention from the bytes: ECX read first
// (`mov eax,[ecx+0x11]`), plain RET, no stack read -> thiscall without arguments. No global, no call, no SEH frame, no x87.
// Verified in the function lab (tests/lab/FUN_005b7410.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b7410(void* self, void* /*edx*/) {
    uint8_t* const p = static_cast<uint8_t*>(h2::rdp(self, 0x11));
    const uint32_t f = h2::rd<uint32_t>(p, 4);
    if ((int32_t)f >= 0) return (uint32_t)(uintptr_t)p;
    uint32_t n = h2::rd<uint32_t>(p, 0xC);
    if (n == 0) return (uint32_t)(uintptr_t)p;
    uint8_t* q = (f & 0x40000000u) ? p + 0x14 + 4 * h2::rd<uint32_t>(p, 0x10) : p + 0x10;
    do {
        q += h2::rd<uint32_t>(q, 4) & 0x3FFFFFFFu;
    } while (--n);
    return (uint32_t)(uintptr_t)q;
}

} // namespace h2::impl
