// ZScrollTexture_Load -- 0x004AD570 -- vtable method of ZScrollTexture: clear flag 0x40, zero the field at +0x96, fetch the input reader through vf9 and let GetValues parse it. Returns true.
//
//   uint32_t __thiscall ZScrollTexture_Load(void* this, uint32_t a1 /*unused*/);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = EAX as 0x004AD460 left it (see below)
//
//   dword[this+8] &= 0xFFFFFFBF;  dword[this+0x96] = 0;               // the vtable pointer is read BEFORE both stores (`mov eax,[esi]`); stores in this order
//   in = this->vf9();                                                 // `call [eax+0x24]`: no stack argument (ZScrollTexture's own target is 0x00422720 GetInput: `lea eax,[ecx+0x34] ; ret`)
//   r  = this->0x004AD460(in);                                        // GetValues: __thiscall, one stack argument (= the vf9 result, `push eax`), RET 4, reads the fields from `in`
//   return (r & 0xFFFFFF00) | 1;                                      // `mov al,1`: only AL written, bits 8..31 are what GetValues left in EAX
//
// Callee-EAX: 0x004AD460 returns through `xor al,al` / `mov al,1` and its EAX bits 8..31 are whatever its inner calls left, and the entry EAX it can pass through is the vf9 result (EAX is
// unchanged between `call [eax+0x24]` and the call), so the call goes through a naked thunk that loads EAX with that result before the call (resolved through h2::resolveCall so the lab
// can mock it). The vf9 call is virtual (a subclass may override it), so it also goes through a thunk that enters with EAX = the vtable pointer (`mov eax,[esi]`).
// The first stack argument of Load is never read (the stack slot is only popped by `ret 4`).
// Convention: vtable data slot only (0x0064E174), asm-derived. Verified in the function lab (tests/lab/ZScrollTexture_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0x24]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ST_CallVf9(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        call dword ptr [eax + 0x24]
        ret  4
    }
}
// mov ecx,obj ; mov eax,in ; push eax ; call fn   (EAX = the vf9 result at the call, which is also the stack argument)
__declspec(naked) uint32_t __stdcall ST_CallGetValues(uintptr_t /*fn*/, void* /*obj*/, uint32_t /*in*/) {
    __asm {
        mov  edx, dword ptr [esp + 4]
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        push eax
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZScrollTexture_Load(void* self, void* /*edx*/, uint32_t /*a1*/) {
    wr<uint32_t>(self, 8, rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    wr<uint32_t>(self, 0x96, 0u);
    const uint32_t in = ST_CallVf9(self);
    const uint32_t r = ST_CallGetValues(h2::resolveCall(0x004AD460), self, in);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
