// FUN_00438ed0 -- 0x00438ED0 -- index into an array of 0x7C-byte records (1-based): record `n` of the array at this+0x3C; n == 0 gives 0.
//
//   uint32_t __thiscall FUN_00438ed0(void* this, uint32_t n);    // RET 4 (callers 0x00438F11 / 0x00438F64 ...: `push eax ; (mov ecx,edi) ; call`); EAX = the record address, or 0
//
//   if (n == 0) return 0;                                         // `mov eax,[esp+4] ; test ; jnz ; ret 4`: EAX = n = 0, ECX is NOT read on this path
//   return [this+0x3C] + n * 0x7C - 0x7C;                         // `imul eax,eax,0x7c ; lea eax,[eax+ecx-0x7c]`, 32-bit wrap-around
//
// EAX is written in full on both paths. Verified in the function lab (tests/lab/FUN_00438ed0.cpp): also with an unreadable `this` when n == 0. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00438ed0(void* self, void* /*edx*/, uint32_t n) {
    if (n == 0u) return 0u;
    const uint32_t base = h2::rd<uint32_t>(self, 0x3C);
    return n * 0x7Cu + base - 0x7Cu;
}

} // namespace h2::impl
