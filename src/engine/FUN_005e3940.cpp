// FUN_005e3940 -- 0x005E3940 -- vtable method (slot 13 of the class with vtable 0x00661360): look an instance up through the singleton accessor, find a record for a1 and forward (a1, a2) to
// the callback object stored in the record; 0 when there is no record.
//
//   uint32_t __thiscall FUN_005e3940(void* this /*unused*/, uint32_t a0 /*unused*/, uint32_t a1, uint32_t a2);       // RET 0xC (data ref 0x00661394: vtable-only slot)
//
//   inst = 0x005E4DC0();                    // __cdecl, no stack argument, plain RET (singleton accessor); the `push esi` (a1) before it is the stack argument of the NEXT call (MSVC pushes the
//                                           //   arguments first and evaluates `this` afterwards): 0x005E4DC0 ignores it and the following RET 4 pops it
//   r = inst.0x005E5500(a1);                // __thiscall, one stack argument (RET 4), ECX = inst; returns a record pointer or 0
//   if (r == 0) return 0;                   // `xor eax,eax`
//   cb = r->0x1C;                           // an object
//   return cb.vf0(a1, a2);                  // call [[cb]+0], ECX = cb, TWO stack arguments (a2 pushed first), EAX = the vtable pointer and EDX = a2 at the call; its result is returned
// Callee-EAX (R1): the vf0 receiver is a loaded object (any class) and the result reaches EAX, so the call goes through a naked thunk that loads ECX, EAX (= the vtable pointer) and EDX (= a2)
// like the original; the lab mock is a naked pass-through that sometimes returns its entry EAX / only AL replaced. 0x005E5500 and 0x005E4DC0 results are used as pointers (never returned).
// Verified in the function lab (tests/lab/FUN_005e3940.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; mov edx,a2 ; push edx ; push a1 ; call [eax]      (slot 0 of obj's vtable, two stack arguments popped by the callee)
__declspec(naked) uint32_t __stdcall FUN_005e3940_CallVf0(void* /*obj*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        mov  edx, dword ptr [esp + 12]
        push edx
        push dword ptr [esp + 12]
        call dword ptr [eax]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005e3940(void* /*ecx*/, void* /*edx*/, uint32_t /*a0*/, uint32_t a1, uint32_t a2) {
    void* const inst = h2::callCdecl<void*>(0x005E4DC0);
    void* const r = h2::callThis<void*>(0x005E5500, inst, a1);
    if (r == nullptr) return 0u;
    void* const cb = h2::rdp(r, 0x1C);
    return FUN_005e3940_CallVf0(cb, a1, a2);
}

} // namespace h2::impl
