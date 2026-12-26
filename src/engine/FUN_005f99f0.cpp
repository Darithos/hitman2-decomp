// FUN_005f99f0 -- 0x005F99F0 -- vtable method (slot 19 of the class with vtable 0x006621D8): if vf3 says yes, run vf0 and vf22 and set the "ready" byte at this+0x801C.
//
//   uint32_t __thiscall FUN_005f99f0(void* this);    // plain RET, no stack argument (callers: the vtable data xref 0x00662224 and 0x005ED028: `mov ecx,esi ; call`)
//
//   r = this.vf3();                                  // call [vt+0xC],  no stack argument, ECX = this; EAX AT THE CALL = the vtable pointer (`mov eax,[esi]`)
//   if ((uint8_t)r == 0) return r;                   // `test al,al ; jnz` : EAX = the whole result of vf3 (the callee may write only AL or nothing)
//   this.vf0();                                      // call [vt+0x0],  no stack argument; the vtable is re-read; result dead
//   r2 = this.vf22();                                // call [vt+0x58], no stack argument; the vtable is re-read; EAX AT THE CALL = the vtable pointer
//   this[0x801C] = 1;                                // `mov al,1 ; mov [esi+0x801C],al`
//   return (r2 & 0xFFFFFF00) | 1;                    // only AL is written, the upper EAX bits stay what vf22 left
//
// Callee-EAX (R1): vf3 and vf22 are virtual calls whose result reaches EAX: both go through naked preload thunks that enter the slot with ECX = this and EAX = the vtable pointer like the
// original (the class of `this` is open, a subclass can override and leave EAX untouched). vf0 does not reach EAX (it is overwritten by `mov eax,[esi]`).
// Verified in the function lab (tests/lab/FUN_005f99f0.cpp): naked mock slots 3 and 22 that sometimes return their entry EAX, or only AL. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0xC]       (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall FUN_005f99f0_Call3(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0xC]
        ret  4
    }
}
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0x58]      (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall FUN_005f99f0_Call22(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x58]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005f99f0(void* self, void* /*edx*/) {
    const uint32_t r = FUN_005f99f0_Call3(self);
    if ((r & 0xFFu) == 0u) return r;
    h2::vcall<uint32_t>(self, 0);
    const uint32_t r2 = FUN_005f99f0_Call22(self);
    h2::wr<uint8_t>(self, 0x801C, 1u);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
