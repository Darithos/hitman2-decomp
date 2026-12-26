// FUN_005fc080 -- 0x005FC080 -- set this+0x7C = 0x3F and, when the COM object at this+4 exists, call its slot 4 (IKsPropertySet::Set-like) with property 1 and the 0x70-byte block at this+0x10.
//
//   uint32_t __thiscall FUN_005fc080(void* this);         // plain RET, no stack argument. No direct caller (vtable slot 2 of the class with vtable 0x006622A0)
//
//   [this+0x7C] = 0x3F ;
//   if (!(o = [this+4])) return 0;                        // `mov eax,[ecx+4] ; test` : EAX = 0 (all of it)
//   return o->vf4(o, 0x00661CB8, 1, 0, 0, this+0x10, 0x70);   // call [vt+0x10]: __stdcall COM method, SEVEN stack arguments (RET 0x1C); ECX = this+0x10 is left over
// EAX AT THE RET: the COM call's result (callee-EAX rule: the call is entered with EAX = o and goes through a naked preload thunk that loads ECX / EAX / EDX like the original), or 0.
// Verified in the function lab (tests/lab/FUN_005fc080.cpp; naked EAX pass-through mock). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov eax,o ; mov ecx,buf ; mov edx,[eax] ; push 0x70 ; push ecx ; push 0 ; push 0 ; push 1 ; push 0x661CB8 ; push eax ; call [edx+0x10]
__declspec(naked) uint32_t __stdcall F5C080_Call4(void* /*o*/, void* /*buf*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        mov  ecx, dword ptr [esp + 8]
        mov  edx, dword ptr [eax]
        push 0x70
        push ecx
        push 0
        push 0
        push 1
        push 0x00661CB8
        push eax
        call dword ptr [edx + 0x10]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005fc080(void* self, void* /*edx*/) {
    void* o = h2::rdp(self, 4);
    h2::wr<uint32_t>(self, 0x7C, 0x3Fu);
    if (!o) return 0u;
    return F5C080_Call4(o, static_cast<uint8_t*>(self) + 0x10);
}

} // namespace h2::impl
