// FUN_005f1b50 -- 0x005F1B50 -- vtable method (slot 0 of the class with vtable 0x00661C08, slot 44 of 0x00661B58; data ref 0x00661C08): ask this (virtual slot 13) for a position, convert it to a
// unit count (position / (this+0x10 >> 1)) and report whether it changed since the last call, giving the old count back as a position.
//
//   uint32_t __thiscall FUN_005f1b50(void* this, uint32_t* a1);    // RET 4; no direct caller (vtable slots only)
//
//   r = this.vf13();                                   // call [vt+0x34], ECX = this, nothing pushed, EAX = the vtable pointer at the call; result left in EAX
//   d = [this+0x10] >> 1;                              // re-read AFTER the call
//   q = r / d;                                         // `xor edx,edx ; div edi`: unsigned; d == 0 raises #DE (divide error) exactly like the original (the lab cannot drive that path)
//   old = [this+0x63B9];
//   if (q == old) return q & 0xFFFFFF00;               // `xor al,al`: EAX = the quotient with AL cleared
//   *a1 = old * d;  [this+0x63B9] = q;                 // in this order (a1 may alias this+0x63B9); imul keeps the low 32 bits
//   return (q & 0xFFFFFF00) | 1;                       // `mov al,1`
//
// Callee-EAX (R1): the result of vf13 becomes the dividend (its upper bits count), the callee of any subclass may leave EAX untouched or write only AL (class 0x00661B58's slot 13 is 0x005EC450,
// whose last instruction is `setz al`), so the call goes through a naked thunk that enters it with EAX = the vtable pointer; the lab mock is a pass-through returning its entry EAX at times.
// Verified in the function lab (tests/lab/FUN_005f1b50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0x34]      (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall FUN_005f1b50_Vf13(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        call dword ptr [eax + 34h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005f1b50(void* self, void* /*edx*/, uint32_t* a1) {
    const uint32_t r = FUN_005f1b50_Vf13(self);
    const uint32_t d = h2::rd<uint32_t>(self, 0x10) >> 1;
    const uint32_t q = r / d;
    const uint32_t old = h2::rd<uint32_t>(self, 0x63B9);
    if (q == old) return q & 0xFFFFFF00u;
    h2::wr<uint32_t>(a1, 0, old * d);
    h2::wr<uint32_t>(self, 0x63B9, q);
    return (q & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
