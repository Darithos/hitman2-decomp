// ZPlayer_RemoveFireTarget -- 0x0045ED70 -- (caller 0x0045EEB2 in CallBackAimInPosition: `mov ecx,esi ; call`) when the object at this+0xB36 answers its vf5 non-zero, ask it (vf13(0))
// and hand that answer back to it through vf8: the three virtual calls of one object, `[this+0xB36]` re-read before each of the last two.
//
//   uint32_t __thiscall ZPlayer_RemoveFireTarget(void* this);     // plain RET, no stack argument; EAX: see below
//
//   o1 = [this+0xB36];  r5 = o1.vf5();                       // `mov eax,[ecx] ; call [eax+0x14]`: NO stack argument (the target ends in RET 0)
//   if (r5 == 0) return r5;                                   // `test eax,eax ; jz` : EAX = r5 = 0 (all of EAX)
//   o2 = [this+0xB36];  vt = *(void**)o2;                     // re-read; EDI = the vtable pointer, kept in a register for the last call (NOT re-read afterwards)
//   r13 = o2.vf13(0)  via vt+0x34;                            // one stack argument (RET 4), ECX = o2
//   o3 = [this+0xB36];                                        // re-read again
//   r8 = o3.vf8(r13)  via vt+0x20;                            // one stack argument (RET 4), ECX = o3, the SAME vtable pointer as the vf13 call
//   return r8;
//
// Callee-EAX (stricter rule): every virtual call goes through a naked thunk that enters the callee with the original's EAX: vf5 with the vtable pointer, vf13 with r5, vf8 with r13
// (`push eax` does not change EAX). The receiver is a loaded pointer (any class), so no slot target is argued from: the arities come from the caller's stack discipline (0 / 1 / 1
// pushed arguments and no `add esp` after the calls). The lab mocks are naked EAX pass-throughs.
// Verified in the function lab (tests/lab/ZPlayer_RemoveFireTarget.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov eax,[ecx] ; call [eax+0x14]   (ECX = obj, EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall RemoveFireTarget_Call5(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 14h]
        ret  4
    }
}
// push 0 ; call [vt+0x34]   (ECX = obj, EAX = eaxIn)
__declspec(naked) uint32_t __stdcall RemoveFireTarget_Call13(void* /*obj*/, void* /*vt*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push 0
        call dword ptr [edx + 34h]
        ret  12
    }
}
// push a ; call [vt+0x20]   (ECX = obj, EAX = eaxIn)
__declspec(naked) uint32_t __stdcall RemoveFireTarget_Call8(void* /*obj*/, void* /*vt*/, uint32_t /*eaxIn*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call dword ptr [edx + 20h]
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZPlayer_RemoveFireTarget(void* self, void* /*edx*/) {
    void* const o1 = h2::rdp(self, 0xB36);
    const uint32_t r5 = RemoveFireTarget_Call5(o1);
    if (r5 == 0u) return r5;
    void* const o2 = h2::rdp(self, 0xB36);
    void* const vt = h2::rdp(o2, 0);
    const uint32_t r13 = RemoveFireTarget_Call13(o2, vt, r5);
    void* const o3 = h2::rdp(self, 0xB36);
    return RemoveFireTarget_Call8(o3, vt, r13, r13);
}

} // namespace h2::impl
