// FUN_005eee00 -- 0x005EEE00 -- vtable method (slot 106 of the class with vtable 0x00661810; data refs 0x006615C8, 0x006619B8): forward two dwords of the record at this->[0x4A04] and the argument to slot 98.
//
//   uint32_t __thiscall FUN_005eee00(void* this, uint32_t a);   // RET 4; EAX = 0 when [this+0x4A04] is null, otherwise the result of the virtual call (nothing writes EAX afterwards)
//
//   p = [this+0x4A04] ; if (p == 0) return 0 ;                 // `xor eax,eax`: all of EAX
//   q = p + [p] ;                                              // the record the object at p points to (self-relative offset)
//   return this.vf98(q[0x2C], q[0x14], a);                       // call [vt+0x188], ECX = this, THREE stack arguments (pushed a, q[0x14], q[0x2C]); slot targets 0x005EEC10 / 0x005EEBB0: RET 0xC
//
// Callee-EAX (R1): the virtual call's result reaches EAX and the slot may return without writing EAX, so it goes through a naked preload thunk that enters the slot with the
// original's EAX = q[0x2C] (the value loaded last, still in EAX at the call). The vtable pointer is read before q[0x14] / q[0x2C] in the original; nothing is written between, so the order is
// not observable. The RET 4 of this function pops `a`; the slot pops the three pushed arguments.
// Verified in the function lab (tests/lab/FUN_005eee00.cpp: naked EAX pass-through mock). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push a ; push k1 ; push k2 ; call [edx+0x188]      (C order of the slot: k2, k1, a)
__declspec(naked) uint32_t __stdcall FUN_005eee00_Call98(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*k2*/, uint32_t /*k1*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [edx + 188H]
        ret  20
    }
}
} // namespace

uint32_t __fastcall FUN_005eee00(void* self, void* /*edx*/, uint32_t a) {
    const uint32_t p = h2::rd<uint32_t>(self, 0x4A04);
    if (p == 0u) return 0u;
    const void* const pp = reinterpret_cast<const void*>(static_cast<uintptr_t>(p));
    const uint32_t q = h2::rd<uint32_t>(pp, 0) + p;
    const void* const qq = reinterpret_cast<const void*>(static_cast<uintptr_t>(q));
    const uint32_t k1 = h2::rd<uint32_t>(qq, 0x14);
    const uint32_t k2 = h2::rd<uint32_t>(qq, 0x2C);
    return FUN_005eee00_Call98(self, k2, k2, k1, a);
}

} // namespace h2::impl
