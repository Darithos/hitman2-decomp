// FUN_0049d840 -- 0x0049D840 -- vtable method (slot 29 of the event class with vtable 0x0064CE88): run FUN_0049d8a0, then delete the object this->0x78 (vf0 with flag 1) if there is one.
//
//   uint32_t __thiscall FUN_0049d840(void* this);   // no stack argument, plain RET; EAX = see below
//
//   r = FUN_0049d8a0(this);                         // call 0x0049D8A0, ECX = this, no stack argument (RET 0)
//   o = this->0x78;  if (o == 0) return r;
//   return o.vf0(1);                                // `mov eax,[ecx]; push 1; call [eax]` (scalar deleting destructor 0x00402120, RET 4); its result is the function's EAX
//
// EAX (R1): `entryEax` is the second parameter. 0x0049D8A0 has early exits that never write EAX (the original's EAX at its entry is the CALLER's EAX), so it is called through a naked
// preload thunk (EAX = entryEax) and its result is returned unchanged on the null path. The virtual call goes through a naked thunk that enters it with EAX = the object's vtable
// pointer (`mov eax,[ecx]`) and the callee's result is returned as it is (o is a loaded pointer: any class).
// Verified in the function lab (tests/lab/FUN_0049d840.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx   -- an original __thiscall callee without stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall F9D840_CallThisEax0(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// mov ecx,obj ; mov eax,[ecx] ; push 1 ; call [eax]
__declspec(naked) uint32_t __stdcall F9D840_Delete(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        call dword ptr [eax]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_0049d840(void* self, uint32_t entryEax) {
    const uint32_t r = F9D840_CallThisEax0(h2::resolveCall(0x0049D8A0), self, entryEax);
    void* const obj = h2::rdp(self, 0x78);
    if (obj == nullptr) return r;
    return F9D840_Delete(obj);
}

} // namespace h2::impl
