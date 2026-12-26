// ZMovementBaseMove_Move -- 0x00458830 -- virtual method of ZMovementBaseMove: clears this+0x1C, then forwards its five arguments to its own virtual methods 16 and 18 (same five arguments to both).
//
//   uint32_t __thiscall Move(void* this, a1, a2, a3, a4, a5);   // RET 0x14 (5 stack dwords)
//   [this+0x1C] = 0 ;                                           // stored AFTER the vtable pointer is loaded and BEFORE the first call (the callee can see it)
//   this->vtable[0x40/4 = 16](a1, a2, a3, a4, a5) ;             // RET 0x14 (the function pops 4 saved registers and RET 0x14: balanced only if the callee pops the five dwords)
//   return this->vtable[0x48/4 = 18](a1, a2, a3, a4, a5) ;      // the vtable pointer is re-read; EAX = the call's result; EAX = the vtable pointer at the call (preload thunk, callee-EAX rule)
// Slots come from the call displacements of this entry (no constructor store read). Verified in tests/lab/ZMovementBaseMove_Move.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov eax,[ecx] ; push a5,a4,a3,a2,a1 ; call [eax+0x48]
__declspec(naked) uint32_t __stdcall ZMovementBaseMove_Move_Call18(void* /*obj*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/, uint32_t /*a5*/) {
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

uint32_t __fastcall ZMovementBaseMove_Move(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0)));    // loaded before the store, like the original
    h2::wr<uint32_t>(self, 0x1C, 0u);
    reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)>(vt[16])(self, a1, a2, a3, a4, a5);
    return ZMovementBaseMove_Move_Call18(self, a1, a2, a3, a4, a5);
}

} // namespace h2::impl
