// FUN_0040ca50 -- 0x0040CA50 -- delete the object held at this+0x28 (slot 0, argument 1), then tail-jump to FUN_0040c940 (which deletes the one at this+0xC).
//
//   uint32_t __thiscall FUN_0040ca50(void* this);         // RET (no stack arguments); data reference at 0x0063B8D8 (a vtable slot)
//
//   obj = this->0x28;
//   if (obj) obj->vf0(1);                                  // `mov eax,[ecx]; push 1; call [eax]`, ECX = obj, the callee pops its argument (RET 4)
//   return 0x0040C940(this);                               // `mov ecx,esi; pop esi; jmp 0x0040C940`: a TAIL CALL (R9): its result is ours
//
// EAX (callee-EAX rule): at the tail jump EAX = the slot-0 callee's EAX (the original had loaded EAX = the vtable pointer for the call, so a destructor that leaves EAX alone hands that back),
//   or, when this->0x28 is null, the caller's EAX unchanged (`uint32_t entryEax`; the stub passes it in EDX). FUN_0040c940 hands that EAX on when ITS field is null (it never writes
//   EAX on that path), so it is called through the naked thunk CallThisEax0 which loads ECX and EAX first, and its own result is returned.
// FUN_0040c940 runs for real in the lab (it is only virtual calls and two field accesses); the tail jump is an `E9` site that is NOT patched.
// Verified in the function lab (tests/lab/FUN_0040ca50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; mov eax, [ecx] ; push 1 ; call [eax]     (the original's sequence; returns the callee's EAX)
__declspec(naked) uint32_t __stdcall FUN_0040ca50_VCall0Del(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        call dword ptr [eax]
        ret  4
    }
}
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall FUN_0040ca50_CallThisEax0(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_0040ca50(void* self, uint32_t entryEax) {
    uint32_t eax = entryEax;
    void* const obj = h2::rdp(self, 0x28);
    if (obj) eax = FUN_0040ca50_VCall0Del(obj);
    return FUN_0040ca50_CallThisEax0(h2::resolveCall(0x0040C940), self, eax);
}

} // namespace h2::impl
