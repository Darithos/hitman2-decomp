// ZMovementBase_Move -- 0x00458350 -- virtual method of ZMovementBase: forwards its five arguments to its own virtual methods 16 and 18 (same five arguments to both).
//
//   uint32_t __thiscall Move(void* this, a1, a2, a3, a4, a5);   // RET 0x14 (5 stack dwords)
//   this->vtable[0x40/4 = 16](a1, a2, a3, a4, a5) ;             // RET 0x14 (stack balance: the function pops 4 saved registers and RET 0x14)
//   return this->vtable[0x48/4 = 18](a1, a2, a3, a4, a5) ;      // the vtable pointer is re-read; EAX = the call's result, EAX = the vtable pointer at the call (preload thunk, callee-EAX rule)
// Slot numbers are relative to the receiver's own vtable (the class is the ZMovementBase family; no constructor store read for this entry, the slots come from the call displacements).
// Verified in tests/lab/ZMovementBase_Move.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov eax,[ecx] ; push a5,a4,a3,a2,a1 ; call [eax+0x48]
__declspec(naked) uint32_t __stdcall ZMovementBase_Move_Call18(void* /*obj*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/, uint32_t /*a5*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        call dword ptr [eax + 0x48]
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZMovementBase_Move(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    h2::vcall<uint32_t>(self, 16, a1, a2, a3, a4, a5);
    return ZMovementBase_Move_Call18(self, a1, a2, a3, a4, a5);
}

} // namespace h2::impl
