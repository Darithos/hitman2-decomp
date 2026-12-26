// FUN_005fc0e0 -- 0x005FC0E0 -- send the 4-byte argument as property 0x80000003 of the set 0x00661CB8 to the COM object at this+4 (slot 4, Set-like). Returns (AL) 1 when the call did not fail.
//
//   uint32_t __thiscall FUN_005fc0e0(void* this, uint32_t value);   // RET 4. No direct caller (vtable slot 7 of the class with vtable 0x006622A0)
//
//   if (!(o = [this+4])) return 0;                        // `mov eax,[ecx+4] ; test ; jnz ; xor al,al ; ret 4`: EAX = 0 (the loaded zero), all of it
//   r = o->vf4(o, 0x00661CB8, 0x80000003, 0, 0, &value, 4);   // call [vt+0x10]: __stdcall COM method, SEVEN stack arguments (RET 0x1C); ECX = the vtable pointer; data = address of the argument slot
//   return (r & 0xFFFFFF00) | ((int32_t)r >= 0);          // `test eax,eax ; setge al`: ONLY AL is written, bits 8..31 are the call's EAX
// EAX AT THE RET (callee-EAX rule): bits 8..31 of the COM call's result survive; the call is entered with EAX = o: naked preload thunk, naked pass-through mock in the test.
// The data pointer is the address of a local copy of the argument (the callee only reads 4 bytes).
// Verified in the function lab (tests/lab/FUN_005fc0e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov eax,o ; mov ecx,[eax] ; push 4 ; push data ; push 0 ; push 0 ; push 0x80000003 ; push 0x661CB8 ; push eax ; call [ecx+0x10]
__declspec(naked) uint32_t __stdcall F5C0E0_Call4(void* /*o*/, const void* /*data*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        mov  ecx, dword ptr [eax]
        push 4
        push dword ptr [esp + 12]
        push 0
        push 0
        push 0x80000003
        push 0x00661CB8
        push eax
        call dword ptr [ecx + 0x10]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005fc0e0(void* self, void* /*edx*/, uint32_t value) {
    void* o = h2::rdp(self, 4);
    if (!o) return 0u;
    const uint32_t r = F5C0E0_Call4(o, &value);
    return (r & 0xFFFFFF00u) | (static_cast<int32_t>(r) >= 0 ? 1u : 0u);
}

} // namespace h2::impl
