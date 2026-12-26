// ZItemTemplateContainer vtable slot 110 -- 0x00478BD0 -- a per-object step done on a helper object `arg`: base-class part, then two calls on `arg`.
//
//   uint32_t __thiscall ZItemTemplateContainer_vf110(ZItemTemplateContainer* this, void* arg);      // RET 4
//
// 1. 0x00472B90 (thiscall, ECX = this) with (arg)                                     (result ignored)
// 2. 0x005C08F0 (thiscall, ECX = arg)  with (this[+0x7C])                             (result ignored; the field is read AFTER step 1 returned)
// 3. 0x005BF900 (thiscall, ECX = arg), no stack arguments
// Returns EAX = the result of 0x005BF900 (the last call; the original is not void).
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF, and the EAX at its entry is, in the original, the result of the previous call, 0x005C08F0 (it always ends with `lea eax,[ebx-4]`; nothing touches EAX
// between that call and `call 0x005BF900`, only `mov ecx,edi`). A C++ call cannot choose EAX, so the call goes through a small naked thunk that loads ECX and EAX (that result) first.
// Verified in the function lab (tests/lab/ZItemTemplateContainer_vf110.cpp), full EAX compared; the lab's 0x005BF900 mock returns the partial EAX about half the time. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZItemTemplateContainer_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZItemTemplateContainer_vf110(void* self, void* /*edx*/, void* arg) {
    h2::callThis<uint32_t>(0x00472B90, self, arg);
    const uint32_t r = h2::callThis<uint32_t>(0x005C08F0, arg, rd<uint32_t>(self, 0x7C));
    return ZItemTemplateContainer_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arg)), r);
}

} // namespace h2::impl
