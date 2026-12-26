// FUN_0046fb30 -- 0x0046FB30 -- timer-list update (called by UpdateTargets 0x00480979 / 0x00480985 with ECX = owner+0x310 / owner+0x378 and one pushed argument): if the byte at *this is non-zero,
// run the callback pass 0x0046FE40(this, a1).
//
//   uint32_t __thiscall FUN_0046fb30(void* this, uint32_t a1);   // RET 4; EAX = the ENTRY EAX with AL = *this when that byte is 0, else the result of 0x0046FE40 (see below)
//
//   r = 0x0046FE10(this);                              // `mov al,[ecx] ; ret`: writes ONLY AL, EAX bits 8..31 are the caller's
//   if ((r & 0xFF) == 0) return r;                     // test al,al ; jz end  -> EAX = the 0x0046FE10 result, never rewritten: `entryEax`
//   return 0x0046FE40(this, a1);                       // `mov eax,[esp+8] ; push eax ; mov ecx,esi ; call` : EAX = a1 AT THE CALL; RET 4
//
// Callee-EAX: 0x0046FE10 writes only AL (so it is called through a naked thunk with EAX = entryEax, ECX = this); 0x0046FE40 can return with EAX untouched or holding only AX (`fnstsw ax`) on its
// paths ending at 0x0046FF06, so it is called through a naked thunk that enters with EAX = a1 like the original. The hook stub copies the caller's EAX into EDX for `entryEax`.
// Verified in the function lab (tests/lab/FUN_0046fb30.cpp), both callees mocked with naked pass-throughs, full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_0046fb30_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall FUN_0046fb30_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call FUN_0046fb30_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// ECX = obj, EAX = eaxIn, call 0x0046FE10 (no stack argument)
__declspec(naked) uint32_t __stdcall FUN_0046fb30_Call46FE10(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        push 0x0046FE10
        call FUN_0046fb30_ResEdx
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        call edx
        ret  8
    }
}
// ECX = obj, EAX = a1, push a1, call 0x0046FE40 (RET 4)
__declspec(naked) uint32_t __stdcall FUN_0046fb30_Call46FE40(void* /*obj*/, uint32_t /*a1*/) {
    __asm {
        push 0x0046FE40
        call FUN_0046fb30_ResEdx
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        push eax
        call edx
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_0046fb30(void* self, uint32_t entryEax, uint32_t a1) {
    const uint32_t r = FUN_0046fb30_Call46FE10(self, entryEax);
    if ((r & 0xFFu) == 0u) return r;
    return FUN_0046fb30_Call46FE40(self, a1);
}

} // namespace h2::impl
