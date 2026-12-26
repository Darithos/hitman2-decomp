// ZBloodSpray vtable slot 54 -- 0x0042D070 -- look an entry up with 0x0042D020 and, if it was found, forward to virtual method 128 (0x200/4) of this object.
//
//   uint32_t __thiscall ZBloodSpray_vf054(ZBloodSpray* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);   // RET 28
//
// idx = 0x0042D020(this, a1, a2)          (__thiscall, RET 8: index of the entry in the list at this+0x1C/+0x20 whose key matches, or 0xFFFFFFFF; writes EAX fully on every path)
// if (idx == 0xFFFFFFFF) return idx;      (EAX = 0xFFFFFFFF)
// return this.vf128(idx, a1, a3, a4, a5, a6)   -- `call [vtable+0x200]`, RET 0x18: the C arguments are (idx, a1, a3, a4, a5, a6); a2 only feeds 0x0042D020 and a7 is only popped
//                                         (the vtable pointer is RE-READ from this+0 after the 0x0042D020 call)
//
// EAX AT THE RET: the vf128 result, or 0xFFFFFFFF. The slot-128 method of ZBloodSpray (0x0042DF80) returns WITHOUT writing EAX when its 4th stack argument (a4 here) is zero
// (`je 0x42E5FF` right after the prologue), i.e. it hands back the EAX it was ENTERED with, which in the original is `idx` (the 0x0042D020 result). Its other paths end with the
// result of a virtual call. A C++ vcall cannot choose EAX, so the call goes through a naked thunk that loads ECX and EAX (= idx) and pushes the six arguments (ZBloodSpray_vf054_ThisEax6).
// The function itself writes EAX on every path before its own ret (`mov eax,[esp+8]` at the top, then the 0x0042D020 result): no entryEax parameter.
//
// Verified in the function lab (tests/lab/ZBloodSpray_vf054.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// push the six stack arguments (a..f; a = first C argument) ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall callee, RET 0x18, entered with a chosen EAX.
__declspec(naked) uint32_t __stdcall ZBloodSpray_vf054_ThisEax6(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f) {
    __asm {
        push dword ptr [esp + 36]          // f   (every push moves the next-lower argument to the same displacement)
        push dword ptr [esp + 36]          // e
        push dword ptr [esp + 36]          // d
        push dword ptr [esp + 36]          // c
        push dword ptr [esp + 36]          // b
        push dword ptr [esp + 36]          // a
        mov  edx, [esp + 28]               // fn   (4 + 24)
        mov  ecx, [esp + 32]               // ecxv
        mov  eax, [esp + 36]               // eaxIn
        call edx                           // pops the six arguments (RET 0x18)
        ret  36
    }
}
} // namespace

uint32_t __fastcall ZBloodSpray_vf054(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t /*a7*/) {
    const uint32_t idx = h2::callThis<uint32_t>(0x0042D020, self, a1, a2);
    if (idx == 0xFFFFFFFFu) return idx;
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(self, 0)));
    return ZBloodSpray_vf054_ThisEax6(reinterpret_cast<uintptr_t>(vt[128]), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), idx, idx, a1, a3, a4, a5, a6);
}

} // namespace h2::impl
