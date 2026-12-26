// FUN_0044a910 -- 0x0044A910 -- shift a code word and decode it: a1->0xC = (a1->0xC << 3) | a3; r = 0x0044A850(a1->0xC); a2->0x18 = r; a2->0x1C = r >> 16; returns r >> 16.
//
//   uint32_t __stdcall FUN_0044a910(void* a1, void* a2, uint32_t a3);        // RET 12, no ECX use; EAX = r >> 16 (logical shift of the callee's 32-bit result)
//
//   v = ([a1+0xC] << 3) | a3;  [a1+0xC] = v;                  // the store comes BEFORE the call
//   r = 0x0044A850(v);                                         // __stdcall, one argument (RET 4); ignores ECX (it only `push ecx`s it as scratch and loads ECX itself)
//   [a2+0x18] = r;  r >>= 16;  [a2+0x1C] = r;  return r;      // a2 is read from the stack AFTER the call (`mov ecx,[esp+0xC]`), the stores are in this order
// Convention: ECX is never read before being written (callers such as FUN_0044A940 do load it, `push 1 ; push esi ; push ebp ; mov ecx,edi ; call 0x44a910`, but it is dead), the
// arguments are read from the stack and the function ends in `ret 0xC`: __stdcall. The hook form is `__fastcall(void* /*ecx*/, void* /*edx*/, a1, a2, a3)`.
// EAX AT THE RET: `shr eax,0x10` writes all of EAX. Callee-EAX: 0x0044A850 writes the full EAX on every path (`mov eax,[esp+0x10]` / `or eax,-1`).
// Verified in the function lab (tests/lab/FUN_0044a910.cpp), 0x0044A850 mocked (stdcall mock: the callee provably ignores ECX), with a1/a2 aliasing cases. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0044a910(void* /*ecx*/, void* /*edx*/, void* a1, void* a2, uint32_t a3) {
    const uint32_t v = (h2::rd<uint32_t>(a1, 0x0C) << 3) | a3;
    h2::wr<uint32_t>(a1, 0x0C, v);
    uint32_t r = h2::callStd<uint32_t>(0x0044A850, v);
    h2::wr<uint32_t>(a2, 0x18, r);
    r >>= 16;
    h2::wr<uint32_t>(a2, 0x1C, r);
    return r;
}

} // namespace h2::impl
