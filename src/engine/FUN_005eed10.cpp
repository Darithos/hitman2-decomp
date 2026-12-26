// FUN_005eed10 -- 0x005EED10 -- vtable method (slot 27 of the class with vtable 0x00661810; data refs 0x0066148C, 0x0066187C): forward two dwords of the record at this->[0x4A04] and the argument to slot 99.
//
//   uint32_t __thiscall FUN_005eed10(void* this, uint32_t a);   // RET 4; EAX = 0 when [this+0x4A04] is null, otherwise the result of the virtual call (nothing writes EAX afterwards)
//
//   p = [this+0x4A04] ; if (p == 0) return 0 ;                 // `xor eax,eax`: all of EAX
//   q = p + [p] ;                                              // the record the object at p points to (self-relative offset)
//   return this.vf99(q[0x18], q[0x00], a);                       // call [vt+0x18C], ECX = this, THREE stack arguments (pushed a, q[0x00], q[0x18]); slot targets 0x005EEC10 / 0x005EEBB0: RET 0xC
//
// Callee-EAX (R1): the virtual call's result reaches EAX and the slot may return without writing EAX, so it goes through a naked preload thunk that enters the slot with the
// original's EAX = q[0x18] (the value loaded last, still in EAX at the call). The vtable pointer is read before q[0x00] / q[0x18] in the original; nothing is written between, so the order is
// not observable. The RET 4 of this function pops `a`; the slot pops the three pushed arguments.
// Verified in the function lab (tests/lab/FUN_005eed10.cpp: naked EAX pass-through mock). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push a ; push k1 ; push k2 ; call [edx+0x18C]      (C order of the slot: k2, k1, a)
__declspec(naked) uint32_t __stdcall FUN_005eed10_Call99(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*k2*/, uint32_t /*k1*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [edx + 18CH]
        ret  20
    }
}
} // namespace

uint32_t __fastcall FUN_005eed10(void* self, void* /*edx*/, uint32_t a) {
    const uint32_t p = h2::rd<uint32_t>(self, 0x4A04);
    if (p == 0u) return 0u;
    const void* const pp = reinterpret_cast<const void*>(static_cast<uintptr_t>(p));
    const uint32_t q = h2::rd<uint32_t>(pp, 0) + p;
    const void* const qq = reinterpret_cast<const void*>(static_cast<uintptr_t>(q));
    const uint32_t k1 = h2::rd<uint32_t>(qq, 0x00);
    const uint32_t k2 = h2::rd<uint32_t>(qq, 0x18);
    return FUN_005eed10_Call99(self, k2, k2, k1, a);
}

} // namespace h2::impl
