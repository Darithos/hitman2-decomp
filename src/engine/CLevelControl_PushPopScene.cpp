// CLevelControl::PushPopScene -- 0x005066C0 -- vtable slot 12 (+0x30) of the CLevelControl vtables: `if (flag) this->vf42(); else this->vf43();` (push / pop the scene; both calls take no
// stack argument).
//
//   uint32_t __thiscall CLevelControl_PushPopScene(void* this, bool flag);   // RET 4; only the LOW BYTE of the argument is tested (`mov al,[esp+4] ; test al,al`)
//
//   flag != 0 : eax = [this] ; call [eax+0xA8]          EAX at the call = the vtable pointer
//   flag == 0 : edx = [this] ; call [edx+0xAC]          EAX at the call = (entry EAX & 0xFFFFFF00) | 0   (AL was loaded with the zero flag byte; bits 8..31 are the CALLER's)
//   return the callee's EAX.
//
// Callee-EAX (R1): the vtable pointer the CLevelControl ctors store (`mov [esi],0x00655020` etc.: 24 vtables) is ONE dword before the first dtor entry, so this function is slot 12
// (+0x30) and BOTH +0xA8 and +0xAC are 0x00404C80, a bare `ret`, in all 24 vtables (integration check of wave si; 0x004FC1A0 `mov eax,2 ; ret 4` is +0xB0, one slot further). A bare
// `ret` leaks the EAX it is entered with and pops nothing, so both calls go through naked thunks that enter with the original's EAX, and the function takes `entryEax` (the second
// parameter) for the pop path. ARITY: the original pushes NOTHING for either call; the lab mocks pop nothing. No direct caller (vtable slot only).
// Verified in the function lab (tests/lab/CLevelControl_PushPopScene.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0xA8]
__declspec(naked) uint32_t __stdcall PushPop_Push(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0xA8]
        ret  4
    }
}
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+0xAC]
__declspec(naked) uint32_t __stdcall PushPop_Pop(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0xAC]
        ret  8
    }
}
} // namespace

uint32_t __fastcall CLevelControl_PushPopScene(void* self, uint32_t entryEax, uint32_t flag) {
    if ((flag & 0xFFu) != 0u) return PushPop_Push(self);
    return PushPop_Pop(self, entryEax & 0xFFFFFF00u);
}

} // namespace h2::impl
