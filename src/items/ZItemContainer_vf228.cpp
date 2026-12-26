// ZItemContainer vtable slot 228 -- 0x00479AB0 -- debug-print style: if the member at +0x8C "has content", write a labelled string to the target object.
//
//   uint32_t __thiscall ZItemContainer_vf228(ZItemContainer* this, void* target);   // RET 4; EAX = 0 when 0x005B2B40 returned 0, else the result of the target->vf8 call
//
//   m = this + 0x8C;
//   r = 0x005B2B40(m);                         // thiscall, no stack args
//   if (r == 0) return 0;                      // (EAX is the zero just tested)
//   vt = target->vtable;                       // loaded BEFORE the next call and not re-read afterwards
//   s = 0x005B3060(m);                         // thiscall, no stack args
//   return vt[0x20/4 = 8](target, 0x006875CC, s);   // thiscall virtual call on `target`; first stack arg 0x006875CC, second = s
//
// EAX AT THE vf8 CALL (review fix, eax audit): the original calls `[EBX+0x20]` right after `PUSH EAX (= s) ; PUSH 0x6875CC ; MOV ECX,EDI`, so EAX = s, the full result of
// 0x005B3060. Many classes' slot 8 is a bare `ret` (0x00403FE0) or otherwise returns without writing EAX (0x005AE010 on one path), and then the ORIGINAL returns s. A plain C++ call
// returns whatever EAX the compiler held. The call therefore goes through a small naked thunk (ZItemContainer_vf228_CallEax2) that loads ECX = target, EAX = s and pushes the
// two stack arguments exactly like the original; the slot is read from the vtable captured BEFORE the 0x005B3060 call. (With the current compiler a plain C++ call would pass by luck,
// because s is the previous call's result and the compiler pushes it straight from EAX; the thunk makes the result independent of the code generator.)
//
// Verified in the function lab (tests/lab/ZItemContainer_vf228.cpp), full EAX compared; the slot-8 mock is a naked EAX pass-through. Hooked into the played set.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn   -- an original __thiscall method with TWO stack arguments (RET 8) that may return without writing EAX.
// a1 is the first C argument (pushed last, at the lower address); this thunk pops its own 5 dwords.
__declspec(naked) uint32_t __stdcall ZItemContainer_vf228_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  edx, [esp + 12]            // fn
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZItemContainer_vf228(void* self, void* /*edx*/, void* target) {
    void* const m = static_cast<uint8_t*>(self) + 0x8C;
    const uint32_t r = h2::callThis<uint32_t>(0x005B2B40, m);
    if (r == 0) return r;
    void** const vt = static_cast<void**>(rdp(target, 0));          // EBX = [EDI] before the call: kept across it
    const uint32_t s = h2::callThis<uint32_t>(0x005B3060, m);
    return ZItemContainer_vf228_CallEax2(reinterpret_cast<uintptr_t>(vt[0x20 / 4]), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(target)), s, 0x006875CCu, s);
}

} // namespace h2::impl
