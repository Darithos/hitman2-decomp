// ZActor vtable slot 7 -- 0x004645E0 -- run the base cleanup 0x004808E0, then clear the pointer at this+0x54B (telling vf375 whether it was set) and re-evaluate via vf353 / vf354.
//
//   uint32_t __thiscall ZActor_vf007(ZActor* this);                          // plain RET; EAX = the result of the LAST virtual call made (vf353 when it returned 0, else vf354), see below
//
// callThis(0x004808E0, this);                                                // result ignored (the original overwrites EAX right after)
// flag = (this->0x54B != 0);  this->0x54B = 0;
// this.vf375(arg);                                                           // arg is NOT just `flag`: see below
// r = this.vf353();  if (r == 0) return 0;  return this.vf354(1);            // EAX at the RET is the last callee's result
//
// The argument of vf375 is the DWORD the original loads from the stack slot where it saved ECX (`push ecx` at entry) after storing only the BYTE `setnz al` into it:
// (this & 0xFFFFFF00) | flag. The upper three bytes are the caller's `this` (junk to the callee, but reproduced exactly: the callee receives a full dword).
//
// EAX AT THE RET, vf354 path: the real vf354 (0x00465680: `mov al,[esp+4] ; mov [ecx+0x5A8],al ; ret 4`) writes only AL, so the upper 24 bits of the result are the EAX it was
// ENTERED with. The original enters it with the vtable pointer (`mov eax,[esi] ; push 1 ; mov ecx,esi ; call [eax+0x588]`); a plain vcall would leave a compiler-chosen value
// there. The call therefore goes through the small naked thunk VCallArg1EaxVt, which loads ECX = this and EAX = the vtable pointer exactly like the original. The result is then
// (vtable & 0xFFFFFF00) | 1 with the real callee. (vf353 is `mov eax,[ecx+..]` and is only compared with 0; the vf353 == 0 path returns 0.)
// Verified in the function lab (tests/lab/ZActor_vf007.cpp), direct call 0x004808E0 mocked, vf354 mocked with the real callee's AL-only behaviour. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// virtual __thiscall call with ONE stack argument and EAX preloaded with the vtable pointer (as the original does just before the call):
//   mov ecx, self ; push arg ; mov eax, [ecx] ; call [eax + byteOffset]   (the callee pops the argument)
__declspec(naked) uint32_t __stdcall VCallArg1EaxVt(void* self, uint32_t byteOffset, uint32_t arg) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        push dword ptr [esp + 12]
        mov  eax, [ecx]
        call dword ptr [eax + edx]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZActor_vf007(void* self, void* /*edx*/) {
    h2::callThis<void>(0x004808E0, self);
    const uint32_t flag = (rd<uint32_t>(self, 0x54B) != 0) ? 1u : 0u;
    wr<uint32_t>(self, 0x54B, 0u);
    h2::vcall<void>(self, 375, (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) & 0xFFFFFF00u) | flag);
    if (h2::vcall<uint32_t>(self, 353) == 0) return 0u;
    return VCallArg1EaxVt(self, 354u * 4u, 1u);
}

} // namespace h2::impl
