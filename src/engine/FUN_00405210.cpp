// FUN_00405210 -- 0x00405210 -- float property setter: when `value` differs from the float at this+0xE4 (or either is NaN), store it and call the notifier 0x00405830(label, value).
//
//   uint32_t __thiscall FUN_00405210(void* this, float value);     // RET 4; callers: `push value ; mov ecx,obj ; call 0x00405210` (the float travels as a raw dword)
//
//   fld [value] ; fcomp [this+0xE4] ; fnstsw ax ; test ah,0x44 ; jnp done          // jnp taken when exactly one of C3/C2 is set = EQUAL (ordered); less, greater and NaN fall through
//   this->0xE4 = value (raw dword) ; return 0x00405830(this /*ECX*/, 0x00680D90 /*address of a .data string*/, value)     // __thiscall, RET 8
//
// EAX AT THE RET:
//   equal path : EAX is never written except by FNSTSW AX (AX only), so EAX = (the caller's EAX & 0xFFFF0000) | the x87 status word of the LIVE FPU (condition codes, TOP, sticky flags).
//                It is reproduced by executing the same FLD/FCOMP/FNSTSW in an __asm block; `entryEax` is the caller's EAX (the hook stub passes it in EDX).
//   other path : `mov eax,[esp+4]` is overwritten by the callee: EAX = the result of 0x00405830. That callee is a SEH-framed formatter that ends in 0x005B28D0 (`mov eax,[ecx]` first), i.e. it writes
//                EAX in full on every path (callee-EAX rule checked: not leaky), so a plain call keeps the result.
// Verified in the function lab (tests/lab/FUN_00405210.cpp: equal / +-0 / less / greater / NaN, fnclex before both calls, FNLAB_PC=24/53). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00405210(void* self, uint32_t entryEax, uint32_t valueBits) {
    const uint32_t cur = h2::rd<uint32_t>(self, 0xE4);
    uint32_t sw;
    __asm {
        fld   dword ptr [valueBits]
        fcomp dword ptr [cur]
        fnstsw ax
        movzx eax, ax
        mov   sw, eax
    }
    const uint32_t cc = (sw >> 8) & 0x44u;                  // test ah,0x44 ; jnp: parity odd = exactly one of C3 / C2 set
    if (cc == 0x40u || cc == 0x04u) return (entryEax & 0xFFFF0000u) | (sw & 0xFFFFu);
    h2::wr<uint32_t>(self, 0xE4, valueBits);
    return h2::callThis<uint32_t>(0x00405830, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00680D90))), valueBits);
}

} // namespace h2::impl
