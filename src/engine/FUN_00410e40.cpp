// FUN_00410e40 -- 0x00410E40 -- vtable method (slot 7 of the class with vtable 0x0063BBFC; data xref 0x0063BC18): ask the object that g_pSysInterface.vf26() returns a question about the string at 0x006835B4
// and report whether the answer is non-zero.
//
//   uint32_t __thiscall FUN_00410e40(void* this /*ignored*/);   // plain RET; EAX = (r & 0xFFFFFF00) | (r != 0), r = the result of the slot-21 call (`setnz al` writes only AL)
//
//   sys = [0x006A8C64];                          // g_pSysInterface (POINTER, read unchecked)
//   obj = sys.vf26();                            // call [vt+0x68] with ECX = sys, no stack argument (target 0x00415B40 for the system interface class: `mov eax,[ecx+0x194C]`)
//   r   = obj.vf21(0x006835B4, 0);               // call [vt+0x54], two stack arguments (the callee pops 8); the first is the ADDRESS of the 0x006835B4 data (gaddr)
//   return (r & 0xFFFFFF00) | (r != 0);
//
// ECX on entry is never read (the original starts with `mov ecx,[0x006A8C64]`). Callee-EAX (R1): `setnz al` keeps EAX bits 8..31 from the slot-21 call, and EAX at that call is obj (`mov ecx,eax`);
// the receiver's class is not known, so the call goes through a naked thunk (ECX = EAX = obj, EDX = vtable), and the lab mock sometimes returns without writing EAX. The slot-26 target
// of the system interface class (0x00415B40) writes all of EAX, so that call stays a plain vcall. ARITY of slot 21 (2 stack args) inferred from the original (no cleanup after the call).
// Verified in the function lab (tests/lab/FUN_00410e40.cpp), full EAX compared; global 0x006A8C64 is a declared pointer fixture. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,[eax] ; push 0 ; push 0x6835B4 ; mov ecx,eax ; call [edx+0x54]     (EAX = ECX = obj, EDX = vtable)
__declspec(naked) uint32_t __stdcall E40_CallV21(void* /*obj*/, void* /*addr*/, uint32_t /*zero*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  edx, [eax]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        mov  ecx, eax
        call dword ptr [edx + 0x54]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_00410e40(void* /*self*/, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    void* const obj = h2::vcall<void*>(sys, 26);
    const uint32_t r = E40_CallV21(obj, h2::gaddr(0x006835B4), 0u);
    return (r & 0xFFFFFF00u) | (r != 0u ? 1u : 0u);
}

} // namespace h2::impl
