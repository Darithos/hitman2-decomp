// FUN_0046fde0 -- 0x0046FDE0 -- convert a time-like integer field to a truncated count: *out = ftol(fabs((float)[this+0x35] * K1) * K2), returns out.   (x87)
//
//   uint32_t __thiscall FUN_0046fde0(void* this, int32_t* out);     // RET 4; EAX = out (`mov eax,ecx` with ecx = the stack argument: all of EAX)
//
//   fild dword [this+0x35] ; fmul dword [0x0063B854] ; fabs ; fmul dword [0x0063BC20] ; call __ftol (0x005A145C) ; [out] = eax ; return out
//
// One direct caller (GetTimePrc, 0x0046FCF9: `lea eax,[esp+4] ; push eax ; mov esi,ecx ; call`, then `[eax]` is dereferenced): __thiscall, one stack argument, EAX read.
// 0x0063B854 / 0x0063BC20 are .rdata float constants (real in the lab, not declared). __ftol (0x005A145C, RET 0, reads no ECX) takes ST0 and leaves the truncated value in EAX
// (EDX:EAX); it is called through h2::resolveCall so the lab can mock it; the x87 chain runs in an __asm block at the live precision control (the game's main thread runs 24-bit).
// `out` is parked in a volatile local across the call (the callee clobbers ECX/EDX).
// Verified in the function lab (tests/lab/FUN_0046fde0.cpp), __ftol mocked, run at FNLAB_PC=24 and 53. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0046fde0(void* self, void* /*edx*/, int32_t* out) {
    volatile uintptr_t vout = reinterpret_cast<uintptr_t>(out);
    const uintptr_t ftolAddr = h2::resolveCall(0x005A145C);
    const uintptr_t base = reinterpret_cast<uintptr_t>(self);
    int32_t k;
    __asm {
        mov   ecx, base
        fild  dword ptr [ecx + 0x35]
        fmul  dword ptr ds:[63B854h]
        fabs
        fmul  dword ptr ds:[63BC20h]
        call  ftolAddr
        mov   k, eax
    }
    h2::wr<int32_t>(reinterpret_cast<void*>(vout), 0, k);
    return static_cast<uint32_t>(vout);
}

} // namespace h2::impl
