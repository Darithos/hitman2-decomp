// FUN_00480440 -- 0x00480440 -- (vtable slot 3 of the vtable at 0x0064ADEC, no direct caller) if this.vf4() is non-zero, call this.vf2(a1, 0).
//
//   uint32_t __thiscall FUN_00480440(void* this, uint32_t a1);   // RET 4; EAX = 0 when vf4 returned 0, else the vf2 call's result
//
//   if (this.vf4() == 0) return 0 ;    // `call [eax+0x10]` (vtable slot 4, no stack argument; 0x00480420 in this vtable: RET 0) ; `test eax,eax ; jz ret`: EAX is the (zero) vf4 result
//   return this.vf2(a1, 0) ;           // `push 0 ; push a1 ; call [edx+8]` (slot 2, two stack arguments, RET 8; 0x004802C0 in this vtable): a1 is the FIRST C argument
//
// Callee-EAX: both virtual calls go through naked preload thunks (a derived class may override either slot, and slot 4's own target returns after `mov al,..`-style early exits):
// EAX at the vf4 call is the vtable pointer (`mov eax,[esi]`), EAX at the vf2 call is a1 (`mov eax,[esp+8]`), EDX = the vtable pointer and ECX = this at both, as in the original.
// The vtable is re-read between the two calls. The vf2 result is the function's EAX; when vf4 returns 0 the whole EAX is 0.
// Verified in the function lab (tests/lab/FUN_00480440.cpp): both slots are naked EAX pass-through mocks. Not hooked into the game.
#include <cstdint>

namespace h2::impl {

namespace {
// mov eax,[esi] ; mov ecx,esi ; call [eax+0x10]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __fastcall FUN_00480440_Call4(void* /*self*/) {
    __asm {
        mov  eax, [ecx]
        call dword ptr [eax + 0x10]
        ret
    }
}
// mov eax,a1 ; mov edx,[esi] ; push 0 ; push eax ; mov ecx,esi ; call [edx+8]   (EAX = a1 at the call)
__declspec(naked) uint32_t __stdcall FUN_00480440_Call2(void* /*self*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 0
        push eax
        call dword ptr [edx + 8]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00480440(void* self, void* /*edx*/, uint32_t a1) {
    if (FUN_00480440_Call4(self) == 0u) return 0u;
    return FUN_00480440_Call2(self, a1);
}

} // namespace h2::impl
