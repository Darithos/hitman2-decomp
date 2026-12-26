// FUN_005fb390 -- 0x005FB390 -- release two owned sub-objects: call slot 0 (scalar deleting destructor, argument 1) of the objects at this+4 and this+8 when they are non-null.
//
//   uint32_t __thiscall FUN_005fb390(void* this);         // plain RET, no stack argument (callers 0x005ED969 / 0x005EE747: `mov ecx,edi ; call`, EAX unused there)
//
//   if (a = [this+4]) a->vf0(1);       // call [vt+0] with ONE stack argument (push 1; the callee pops it), ECX = a
//   if (b = [this+8]) b->vf0(1);       // the dword is re-read after the first call
//   return EAX ;
// EAX AT THE RET (callee-EAX rule): nothing is written when both pointers are null (the caller's EAX comes back: `entryEax`); a non-null pointer puts the vtable pointer in EAX
// (`mov eax,[ecx]`) and the virtual callee's result stays there. The second call is entered with EAX = whatever EAX is at that point (the first call's result, or the entry EAX
// when the first pointer was null): `mov edx,[ecx]` does not touch EAX. Both calls therefore go through naked preload thunks.
// Verified in the function lab (tests/lab/FUN_005fb390.cpp; naked EAX pass-through mocks, EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push 1 ; call [eax]      (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F5390_Call1(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push 1
        call dword ptr [eax]
        ret  4
    }
}
// mov ecx,obj ; mov edx,[ecx] ; push 1 ; call [edx]      (EAX = the value EAX had at that point)
__declspec(naked) uint32_t __stdcall F5390_Call2(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push 1
        call dword ptr [edx]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005fb390(void* self, uint32_t entryEax) {
    uint32_t eax = entryEax;
    void* a = h2::rdp(self, 4);
    if (a) eax = F5390_Call1(a);
    void* b = h2::rdp(self, 8);
    if (b) eax = F5390_Call2(b, eax);
    return eax;
}

} // namespace h2::impl
