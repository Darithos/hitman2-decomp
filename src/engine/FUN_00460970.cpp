// FUN_00460970 -- 0x00460970 -- *(int*)this = ftol(x * [0x0063BC20]); returns this.   (x87)
//
//   void* __thiscall FUN_00460970(void* this, float x);          // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   fld [esp+4] ; fmul dword [0x0063BC20] ; call __ftol (0x005A145C) ; mov [esi],eax ; mov eax,esi
//
// Callers (30 direct sites, e.g. FUN_004607F0 0x00460889, FUN_00488980 0x00488A08): `mov ecx,this ; push x ; call` and the result is a pointer. 0x0063BC20 is a .rdata float constant (real in
// the lab, not declared). __ftol (0x005A145C, 39 bytes, RET 0, reads no ECX) takes ST0 and leaves the truncated value in EAX; it is called through h2::resolveCall so the lab can mock it, and the x87
// FLD/FMUL run in an __asm block at the live precision control. `this` is parked in a volatile local across the call (the callee clobbers ECX/EDX).
// Verified in the function lab (tests/lab/FUN_00460970.cpp), __ftol mocked. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00460970(void* self, void* /*edx*/, float x) {
    volatile uintptr_t vself = reinterpret_cast<uintptr_t>(self);
    const uintptr_t ftolAddr = h2::resolveCall(0x005A145C);
    int32_t k;
    __asm {
        fld   dword ptr [x]
        fmul  dword ptr ds:[63BC20h]
        call  ftolAddr
        mov   k, eax
    }
    h2::wr<int32_t>(reinterpret_cast<void*>(vself), 0, k);
    return reinterpret_cast<void*>(vself);
}

} // namespace h2::impl
