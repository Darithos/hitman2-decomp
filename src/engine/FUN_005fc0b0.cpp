// FUN_005fc0b0 -- 0x005FC0B0 -- send the 4-byte argument as property 2 of the set 0x00661CB8 to the COM object at this+4 (slot 4, Set-like). Returns 1 when the call did not fail (hr >= 0).
//
//   uint32_t __thiscall FUN_005fc0b0(void* this, uint32_t value);   // RET 4. No direct caller (vtable slot 6 of the class with vtable 0x006622A0; FUN_005fc070 tail-jumps here)
//
//   if (!(o = [this+4])) return 0;                        // `mov eax,[ecx+4] ; test ; jnz ; ret 4`: EAX = 0 (all of it)
//   hr = o->vf4(o, 0x00661CB8, 2, 0, 0, &value, 4);       // call [vt+0x10]: __stdcall COM method, SEVEN stack arguments (RET 0x1C); the data pointer is the address of the ARGUMENT SLOT itself
//   return (hr >= 0) ? 1 : 0;                             // `xor ecx,ecx ; test eax,eax ; setge cl ; mov eax,ecx`: all of EAX
// The data pointer is passed as the address of a local copy here (the callee only reads the 4 bytes: propData of a Set); ECX at the call is the vtable pointer (`mov ecx,[eax]`).
// EAX AT THE RET: 0 or 1, all 32 bits. The COM result only feeds the sign test; the thunk still enters the callee with EAX = o like the original.
// Verified in the function lab (tests/lab/FUN_005fc0b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov eax,o ; mov ecx,[eax] ; push 4 ; push data ; push 0 ; push 0 ; push 2 ; push 0x661CB8 ; push eax ; call [ecx+0x10]
__declspec(naked) uint32_t __stdcall F5C0B0_Call4(void* /*o*/, const void* /*data*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        mov  ecx, dword ptr [eax]
        push 4
        push dword ptr [esp + 12]
        push 0
        push 0
        push 2
        push 0x00661CB8
        push eax
        call dword ptr [ecx + 0x10]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005fc0b0(void* self, void* /*edx*/, uint32_t value) {
    void* o = h2::rdp(self, 4);
    if (!o) return 0u;
    const int32_t hr = static_cast<int32_t>(F5C0B0_Call4(o, &value));
    return (hr >= 0) ? 1u : 0u;
}

} // namespace h2::impl
