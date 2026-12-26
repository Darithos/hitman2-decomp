// FUN_005277a0 -- 0x005277A0 -- virtual method (vtable slots at 0x00659540, 0x00659588, 0x006595C8; no direct caller) of the classes with ctor FUN_00527730 / FUN_00527d60 / FUN_00527e00:
// ask the object at this+0x08 for something through its slot 135, remember the result at this+0x24 and call 0x0047B880 on it with (13.0f, 0x00528210, 0).
//
//   uint32_t __thiscall FUN_005277a0(void* this);        // plain RET, no stack argument; EAX = (0x0047B880's result & 0xFFFFFF00) | 1  (`mov al,1`: only AL is written)
//
//   obj = this[+0x08];  a = this[+0x14];
//   r   = obj->vf135(a, 5);                              // call [vt+0x21C], 2 stack arguments (pushed 5 first, then a), ECX = obj, EAX = the vtable pointer at the call
//   this[+0x24] = r;
//   r2  = 0x0047B880(r, 13.0f (0x41500000), 0x00528210 (a code address, passed as a value), 0);   // __thiscall, RET 0xC (3 stack arguments), ECX = r, EAX = r at the call
//   return (r2 & 0xFFFFFF00) | 1;
//
// Callee-EAX (R1): `mov al,1` keeps bits 8..31 of whatever 0x0047B880 left in EAX; a callee that returns without writing EAX would hand back the EAX it was entered with (= r, the
// slot-135 result, still in EAX when `mov ecx,eax` copied it). The slot-135 call is a virtual call of an unknown class (its result is stored and used as `this`: a callee that returns
// without writing EAX would give the vtable pointer). Both calls therefore go through naked thunks that load ECX / EAX / the stack arguments like the original; the lab mocks are
// naked EAX pass-throughs.
// Verified in the function lab (tests/lab/FUN_005277a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl F77A0_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall F77A0_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call F77A0_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov ecx,obj ; mov eax,[ecx] ; push 5 ; push a ; call [eax+0x21C]     (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F77A0_Call21C(void* /*obj*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 5
        push dword ptr [esp + 12]
        call dword ptr [eax + 21Ch]
        ret  8
    }
}
// mov ecx,r ; mov eax,r ; push 0 ; push 0x528210 ; push 0x41500000 ; call 0x0047B880     (EAX = r at the call; the stack arguments arrive in C order)
__declspec(naked) uint32_t __stdcall F77A0_Call47B880(void* /*r*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        push 0x0047B880
        call F77A0_ResEdx
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_005277a0(void* self, void* /*edx*/) {
    void* const obj = h2::rdp(self, 0x08);
    const uint32_t a = h2::rd<uint32_t>(self, 0x14);
    const uint32_t r = F77A0_Call21C(obj, a);
    h2::wr<uint32_t>(self, 0x24, r);
    const uint32_t r2 = F77A0_Call47B880(reinterpret_cast<void*>(static_cast<uintptr_t>(r)), 0x41500000u, 0x00528210u, 0u);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
