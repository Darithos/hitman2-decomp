// ZHitmanActionRetrieveSniper_CallBack -- 0x00527050 -- ZHitmanActionRetrieveSniper::CallBack (virtual, vtable slot at 0x00659468, no direct caller): the per-step callback of the action.
//
//   uint32_t __thiscall ZHitmanActionRetrieveSniper_CallBack(void* this);        // plain RET, no stack argument; EAX = (callee result & 0xFFFFFF00) | AL, see below
//
//   n = (int32_t)this[+0x1C];  this[+0x1C] = n + 1;                               // `cmp eax,1 ; lea edx,[eax+1] ; mov [ecx+0x1C],edx ; jge` (signed)
//   if (n < 1) {
//       s = (int32_t)this[+0x18];
//       if (s == 1)      0x00527090(this);                                        // helper, __thiscall, no stack argument, plain RET; EAX at the call = 1
//       else if (s == 0) 0x00527150(this);                                        // helper (named PackSniper in the symbol table; the PS2 twin calls PackSniper for s==1 and UnpackSniper for s==0, names swapped vs. the PC addresses), __thiscall, no stack argument, plain RET; EAX at the call = 0
//       return (EAXafter & 0xFFFFFF00) | 1;                                       // `mov al,1`: only AL is written
//   }
//   this->vf7();                                                                  // call [vt+0x1C], no stack argument, ECX = this, EAX = the vtable pointer at the call
//   return (EAXafter & 0xFFFFFF00);                                               // `xor al,al`: only AL is written
//
// EAX (R1 / callee-EAX): `mov al,1` / `xor al,al` keep bits 8..31 of whatever EAX holds then: the callee's result after a call (its last instruction is itself a virtual call, so it
// may leave EAX untouched), or [this+0x18] when s is neither 0 nor 1 (no call). Both direct calls and the virtual call go through naked thunks that load EAX like the original
// (1, 0, the vtable pointer); the lab mocks are naked EAX pass-throughs that sometimes return without writing EAX or only AL.
// Verified in the function lab (tests/lab/ZHitmanActionRetrieveSniper_CallBack.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl CallBack_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall CallBack_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call CallBack_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// ECX = this, EDX = the EAX the original has at the call; tail-jumps into the callee (thiscall, no stack argument, plain RET).
__declspec(naked) uint32_t __fastcall CallBack_Call527090(void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  eax, edx
        push 0x00527090
        call CallBack_ResEdx
        jmp  edx
    }
}
__declspec(naked) uint32_t __fastcall CallBack_Call527150(void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  eax, edx
        push 0x00527150
        call CallBack_ResEdx
        jmp  edx
    }
}
// mov eax,[ecx] ; call [eax+0x1C]      (EAX = the vtable pointer at the call; no stack argument)
__declspec(naked) uint32_t __fastcall CallBack_CallVf7(void* /*self*/, void* /*edx*/) {
    __asm {
        mov  eax, dword ptr [ecx]
        call dword ptr [eax + 1Ch]
        ret
    }
}
} // namespace

uint32_t __fastcall ZHitmanActionRetrieveSniper_CallBack(void* self, void* /*edx*/) {
    const int32_t n = h2::rd<int32_t>(self, 0x1C);
    h2::wr<uint32_t>(self, 0x1C, static_cast<uint32_t>(n) + 1u);
    if (n < 1) {
        const int32_t s = h2::rd<int32_t>(self, 0x18);
        uint32_t eax = static_cast<uint32_t>(s);
        if (s == 1) eax = CallBack_Call527090(self, 1u);
        else if (s == 0) eax = CallBack_Call527150(self, 0u);
        return (eax & 0xFFFFFF00u) | 1u;
    }
    const uint32_t r = CallBack_CallVf7(self, nullptr);
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl
