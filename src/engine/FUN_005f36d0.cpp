// FUN_005f36d0 -- 0x005F36D0 -- slot 13 of the vtable 0x00661F24 (data ref 0x00661F58): ask this.vf13() for a position, divide it by (this+0x10 >> 1) and report whether the quotient changed.
//
//   uint32_t __thiscall FUN_005f36d0(void* this, uint32_t* pOut);    // RET 4; vtable data ref only, no direct caller: convention read from the asm (ECX read first, one stack argument)
//
//   q = this.vf13() / (this.[0x10] >> 1);        // call [vt+0x34], no stack argument (EAX = its result = the dividend, EDX:EAX = 0:EAX, unsigned DIV; a divisor of 0 faults like the original)
//   old = [this+0x63BA];
//   if (q == old) return (q & 0xFFFFFF00);       // `xor al,al`: only AL written, EAX = the quotient with the low byte cleared
//   *pOut = old * (this.[0x10] >> 1);            // IMUL (low 32 bits); stored BEFORE the field update (pOut may alias this+0x63BA)
//   [this+0x63BA] = q;
//   return (q & 0xFFFFFF00) | 1;                 // `mov al,1`
//
// Callee-EAX rule: the virtual call is made through a naked thunk that enters it with EAX = the vtable pointer like the original (`mov eax,[esi] ... call [eax+0x34]`); its result is the
// dividend, so every bit of it matters. The slot-13 target of the receiver's class was NOT identified (the receiver is not a class whose vtable is known in data/vtables_raw.json); the
// callee takes no stack argument in the original (nothing is pushed), the thunk keeps that.
// Verified in the function lab (tests/lab/FUN_005f36d0.cpp); the divide-by-zero path (this+0x10 < 2) is not driven. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov eax,[esi] ; call [eax+0x34]   (ECX = this, EAX = the vtable pointer at the call, no stack argument)
__declspec(naked) uint32_t __stdcall F36D0_Call13(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 34h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005f36d0(void* self, void* /*edx*/, uint32_t* pOut) {
    const uint32_t dividend = F36D0_Call13(self);
    const uint32_t divisor = h2::rd<uint32_t>(self, 0x10) >> 1;
    const uint32_t q = dividend / divisor;
    const uint32_t old = h2::rd<uint32_t>(self, 0x63BA);
    if (q == old) return q & 0xFFFFFF00u;
    *pOut = old * divisor;
    h2::wr<uint32_t>(self, 0x63BA, q);
    return (q & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
