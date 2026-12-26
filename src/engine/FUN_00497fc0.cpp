// FUN_00497FC0 -- 0x00497FC0 -- *dst = *src - ftol(x * [0x0063BC1C]); returns dst.   (x87)
//
//   uint32_t __fastcall FUN_00497fc0(int* dst /*ECX*/, int* src /*EDX*/, float x /*stack*/);   // RET 4: ECX and EDX are INPUTS (a true register convention), one float on the stack
//
//   fld [esp+4] ; fmul dword [0x0063BC1C] ; call __ftol (0x005A145C) ; *dst = *src - eax ; return dst
//   (`mov ecx,[edi]` re-reads *src AFTER the __ftol call; `mov eax,esi` = dst is the whole EAX the callers see.)
//
// Callers (direct, 7 sites: FUN_00497E60, FUN_00497FF0, EvaluateFuzzy x5) load ECX = &out, EDX = &base and push one float; the first one (0x00497EF0) goes on with `push eax` where EAX is
// the returned dst pointer, so EAX is read. 0x0063BC1C is a .rdata float constant (real in the lab, not declared). __ftol (0x005A145C, 39 bytes, RET 0, reads no ECX) takes ST0 and leaves
// the truncated value in EAX (EDX:EAX); it is called through h2::resolveCall so the lab can mock it; the x87 FLD/FMUL run in an __asm block at the live precision control.
// The two pointers are parked in volatile locals across the call (the callee clobbers ECX/EDX).
// Verified in the function lab (tests/lab/FUN_00497fc0.cpp), __ftol mocked. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00497fc0(void* dst, void* src, float x) {
    volatile uintptr_t vdst = reinterpret_cast<uintptr_t>(dst);
    volatile uintptr_t vsrc = reinterpret_cast<uintptr_t>(src);
    const uintptr_t ftolAddr = h2::resolveCall(0x005A145C);
    int32_t k;
    __asm {
        fld   dword ptr [x]
        fmul  dword ptr ds:[63BC1Ch]
        call  ftolAddr
        mov   k, eax
    }
    const int32_t base = h2::rd<int32_t>(reinterpret_cast<void*>(vsrc), 0);
    h2::wr<int32_t>(reinterpret_cast<void*>(vdst), 0, base - k);
    return static_cast<uint32_t>(vdst);
}

} // namespace h2::impl
