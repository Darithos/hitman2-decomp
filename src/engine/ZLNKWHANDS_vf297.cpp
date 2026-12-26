// ZLNKWHANDS vtable slot 297 -- 0x00482590 -- raise the float at +0x205 to 1.0 when it is below 0.3 (the float at 0x0063BC34).
//
//   uint32_t __thiscall ZLNKWHANDS_vf297(ZLNKWHANDS* this);                  // RET; RETURNS EAX (callers read it): (caller's EAX & 0xFFFF0000) | x87 status word, see below
//
// An ordered "less than" only: NaN is left alone.
//
// EAX AT THE RET (ENTRY-EAX + x87 status; it was `void` until 2026-10-11): the code is `fld [this+0x205]; fcomp [0x0063BC34]; fnstsw ax; test ah,5; jp skip;
// mov [this+0x205],1.0f; ret` -- on BOTH paths the only write to EAX is `fnstsw ax`, so EAX = (caller's EAX & 0xFFFF0000) | the x87 status word of the LIVE FPU
// (condition codes C0/C2/C3 of the compare, TOP, the sticky exception bits). `entryEax` is the caller's EAX (the hook stub copies it into EDX for functions whose 2nd
// parameter is named so). The status word is reproduced by running the same FLD / FCOMP / FNSTSW AX on the same FPU in an __asm block, so it is identical in the
// hooked game. `test ah,5 ; jp`: the store happens when exactly one of C0 (bit 8) / C2 (bit 10) is set (parity odd) = "less than" (C0) [C2 alone does not occur].
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf297.cpp), full EAX compared (fnclex before both calls). HOOKED in the played set.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKWHANDS_vf297(void* self, uint32_t entryEax) {
    const void* const fp = static_cast<const uint8_t*>(self) + 0x205;
    uint32_t sw;
    __asm {
        mov   ecx, fp
        fld   dword ptr [ecx]
        fcomp dword ptr ds:[0x0063BC34]
        fnstsw ax
        movzx eax, ax
        mov   sw, eax
    }
    const uint32_t cc = (sw >> 8) & 5u;                     // test ah,5 ; jp: skip the store when the parity is even (neither flag, or both = unordered)
    if (cc == 1u || cc == 4u) wr<uint32_t>(self, 0x205, 0x3F800000u);
    return (entryEax & 0xFFFF0000u) | (sw & 0xFFFFu);       // FNSTSW AX is the last write to EAX
}

} // namespace h2::impl
