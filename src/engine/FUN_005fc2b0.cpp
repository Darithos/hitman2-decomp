// FUN_005fc2b0 -- 0x005FC2B0 -- when the COM object at this+4 exists: set this+0x4C = 7 and send the 0x48-byte block at this+8 as property 0x80000001 of the set 0x00661CC8 (slot 4, Set-like).
//
//   uint32_t __thiscall FUN_005fc2b0(void* this);         // plain RET, no stack argument. No direct caller (vtable slot 2 of the class with vtable 0x006622CC)
//
//   if (!(o = [this+4])) return 0;                        // `mov eax,[ecx+4] ; test ; jz ret`: EAX = 0 (the loaded zero), all of it; nothing is written
//   [this+0x4C] = 7 ;
//   return o->vf4(o, 0x00661CC8, 0x80000001, 0, 0, this+8, 0x48);   // call [vt+0x10]: __stdcall COM method, SEVEN stack arguments (RET 0x1C); ECX = this+8 is left over
// EAX AT THE RET: the COM call's result (callee-EAX rule: entered with EAX = o; naked preload thunk loads ECX / EAX / EDX like the original), or 0.
// Verified in the function lab (tests/lab/FUN_005fc2b0.cpp; naked EAX pass-through mock). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov eax,o ; mov ecx,buf ; mov edx,[eax] ; push 0x48 ; push ecx ; push 0 ; push 0 ; push 0x80000001 ; push 0x661CC8 ; push eax ; call [edx+0x10]
__declspec(naked) uint32_t __stdcall F5C2B0_Call4(void* /*o*/, void* /*buf*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        mov  ecx, dword ptr [esp + 8]
        mov  edx, dword ptr [eax]
        push 0x48
        push ecx
        push 0
        push 0
        push 0x80000001
        push 0x00661CC8
        push eax
        call dword ptr [edx + 0x10]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005fc2b0(void* self, void* /*edx*/) {
    void* o = h2::rdp(self, 4);
    if (!o) return 0u;
    h2::wr<uint32_t>(self, 0x4C, 7u);
    return F5C2B0_Call4(o, static_cast<uint8_t*>(self) + 8);
}

} // namespace h2::impl
