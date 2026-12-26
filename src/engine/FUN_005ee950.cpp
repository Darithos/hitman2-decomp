// FUN_005ee950 -- 0x005EE950 -- vtable method (slot 43 of the class with vtable 0x00661810; data ref 0x006618BC; also called directly from FUN_005ebb30): two virtual calls on this, returns true in AL.
//
//   uint32_t __thiscall FUN_005ee950(void* this);       // plain RET, no stack argument; EAX = (r2 & 0xFFFFFF00) | 1 (`mov al,1` writes only AL), r2 = the result of the second call
//
//   this.vf42();                                        // call [vt+0xA8], ECX = this, no stack argument (slot target 0x005EFB80, a tail thunk); its result is overwritten by `lea eax`
//   r2 = this.vf102(this+0x4AB4);                       // vtable re-read; call [vt+0x198], ECX = this, one stack argument (slot target 0x005F0E60, RET 4); EAX = this+0x4AB4 at the call
//   return (r2 & 0xFFFFFF00) | 1;
//
// Callee-EAX (R1): the second call's result reaches EAX (bits 8..31) and a virtual callee may return without writing EAX, so it goes through a naked preload thunk that enters
// the slot with EAX = this+0x4AB4 like the original. The first call's result is dead (`lea eax,[esi+0x4AB4]` overwrites EAX); it still enters the slot with EAX = the vtable pointer
// (`mov eax,[esi]`), which a thunk reproduces for completeness.
// Verified in the function lab (tests/lab/FUN_005ee950.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0xA8]      (EAX = the vtable pointer at the call, as in the original; no stack argument)
__declspec(naked) uint32_t __stdcall FUN_005ee950_Call0A8(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0A8h]
        ret  4
    }
}
// mov ecx,obj ; mov eax,arg ; mov edx,[ecx] ; push eax ; call [edx+0x198]      (EAX = the argument at the call)
__declspec(naked) uint32_t __stdcall FUN_005ee950_Call198(void* /*obj*/, uint32_t /*arg = eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 198h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005ee950(void* self, void* /*edx*/) {
    FUN_005ee950_Call0A8(self);
    const uint32_t r2 = FUN_005ee950_Call198(self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x4AB4u);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
