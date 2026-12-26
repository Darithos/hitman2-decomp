// ZBUTTON vtable slot 186 -- 0x004BED60 -- when the button is not disabled (+0x70 != 0x20): if its state (+0xA4) is 1, call vf205(flag) with flag = !vf207(); then tail-jump to 0x004BFB60.
//
//   uint32_t __thiscall ZBUTTON_vf186(ZBUTTON* this);               // RET; EAX = see below
//
// if (this->0x70 == 0x20) return;                          -- EAX untouched: the caller's EAX (entryEax)
// if (this->0xA4 == 1) {
//     if (this.vf207() & 0xFF)  this.vf205(0);             -- vf207 = slot 0x33C/4, tests AL only; vf205 = slot 0x334/4, one stack arg
//     else                      this.vf205(1);
// }
// tail jump 0x004BFB60(this)  (__thiscall, no stack args; the function's EAX is its EAX)
//
// EAX at the jump: the result of the vf205 call (it can return with only AL written: 0x004BEBD0 tail-jumps into slot 180 and starts with `mov al,[esp+4]`), or the caller's EAX
// when state != 1. The callee 0x004BFB60 does not write EAX on its `[this+0x70] == 0x20` path (EAX = its entry EAX) and otherwise returns a virtual call's result, so both the
// vf205 call (entry EAX = the vf207 result or the vtable pointer, as in the original) and the 0x004BFB60 call go through naked thunks that load ECX and EAX first.
// vf207's target (0x004BEC00 for all three classes with this vf186) writes the whole EAX, so it is a plain vcall. `entryEax` = the caller's EAX.
// Verified in the function lab (tests/lab/ZBUTTON_vf186.cpp), full EAX compared with a random entry EAX and mocks that return partial EAX.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZBUTTON_vf186_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   -- __thiscall callee with one stack argument (it pops it).
__declspec(naked) uint32_t __stdcall ZBUTTON_vf186_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZBUTTON_vf186(void* self, uint32_t entryEax) {
    if (rd<uint32_t>(self, 0x70) == 0x20u) return entryEax;
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    uint32_t eax = entryEax;
    if (rd<uint32_t>(self, 0xA4) == 1u) {
        const uint32_t r = h2::vcall<uint32_t>(self, 207);
        const uint32_t vt = rd<uint32_t>(self, 0);
        void** const slots = reinterpret_cast<void**>(static_cast<uintptr_t>(vt));
        const uintptr_t fn = reinterpret_cast<uintptr_t>(slots[205]);
        if ((r & 0xFFu) != 0) eax = ZBUTTON_vf186_CallEax1(fn, me, r, 0u);        // EAX at the call = the vf207 result
        else                  eax = ZBUTTON_vf186_CallEax1(fn, me, vt, 1u);       // EAX at the call = the vtable pointer
    }
    return ZBUTTON_vf186_CallEax0(h2::resolveCall(0x004BFB60), me, eax);
}

} // namespace h2::impl
