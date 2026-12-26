// FUN_00428590 -- 0x00428590 -- release the three owned objects of this (reached through the jump thunk thunk_FUN_00428590 at 0x00425D40): free the buffer at this+4, then delete the objects at
// this+0 and this+0x10 through their scalar deleting destructors.
//
//   uint32_t __thiscall FUN_00428590(void* this);      // plain RET, no stack argument; EAX = the last callee's EAX, with a chain of cases (see below)
//
//   eax = this->4 ;  if (eax) eax = 0x004029D0(eax);              // operator_delete, __cdecl, `push eax ; call ; add esp,4`, EAX = the pointer at the call; the result stays in EAX (the real delete
//                                                                  //   ends in `call [vt+0xC]` or `jmp 0x005A0D12`: not a full write we can rely on)
//   o1 = this->0 ;   if (o1) eax = o1.vf0(1);                      // call [vt], one stack argument (1), EAX at the call = o1's vtable pointer (`mov eax,[ecx]`)
//   o2 = this->0x10 ; if (o2) eax = o2.vf0(1);                     // call [vt], one stack argument (1), EAX at the call = the EAX of the previous step (only EDX is loaded from the vtable)
//   return eax ;                                                    // each field is read AFTER the previous call (mocks / callees may change them)
//
// EAX AT THE RET: every path writes EAX first (`mov eax,[esi+4]`), so no `entryEax`; afterwards it is the last callee's EAX unchanged, and each callee may leave EAX alone (callee-EAX rule), so
// the three calls go through naked thunks that load ECX/EAX like the original (F8590_Del, F8590_Dtor1, F8590_Dtor2 with the running EAX).
// Verified in the function lab (tests/lab/FUN_00428590.cpp). Not hooked into the game. Slot 0 of the two objects is assumed to take one stack argument (the pushed 1: scalar deleting
// destructors, RET 4); the classes of the two fields were not identified.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,p ; push eax ; call fn ; add esp,4                         (fn = the lab-resolvable address of the __cdecl operator delete; EAX = p at the call)
__declspec(naked) uint32_t __stdcall F8590_Del(uintptr_t /*fn*/, void* /*p*/) {
    __asm {
        mov  eax, [esp + 8]
        push eax
        call dword ptr [esp + 8]
        add  esp, 4
        ret  8
    }
}
// mov ecx,o ; mov eax,[ecx] ; push 1 ; call [eax]                    (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F8590_Dtor1(void* /*o*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        call dword ptr [eax]
        ret  4
    }
}
// mov ecx,o ; mov edx,[ecx] ; mov eax,eaxIn ; push 1 ; call [edx]    (EAX = the running EAX at the call)
__declspec(naked) uint32_t __stdcall F8590_Dtor2(void* /*o*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 1
        call dword ptr [edx]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00428590(void* self, void* /*edx*/) {
    void* const p4 = h2::rdp(self, 4);
    uint32_t eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p4));
    if (p4) eax = F8590_Del(h2::resolveCall(0x004029D0), p4);
    void* const o1 = h2::rdp(self, 0);
    if (o1) eax = F8590_Dtor1(o1);
    void* const o2 = h2::rdp(self, 0x10);
    if (o2) eax = F8590_Dtor2(o2, eax);
    return eax;
}

} // namespace h2::impl
