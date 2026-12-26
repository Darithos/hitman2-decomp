// FUN_0042c170 -- 0x0042C170 -- forward to slot 36 (displacement 0x90) of g_pSysInterface with the argument 0 and return its result.
//
//   uint32_t __thiscall FUN_0042c170(void* this /*unused*/);    // plain RET, no stack argument, ECX is NOT read (`mov ecx,[0x6A8C64]` is the first instruction); referenced only from the vtable (data ref 0x0063B290)
//
//   sys = [0x006A8C64];                                          // global POINTER (g_pSysInterface), used unchecked
//   return sys->vf36(0);                                         // `mov eax,[ecx] ; push 0 ; call [eax+0x90]`: __thiscall, ECX = sys, ONE stack argument (RET 4 in the runtime class' slot)
//
// Callee-EAX (R1): the original's EAX at the call is the vtable pointer (`mov eax,[ecx]`, then only `push 0`), and the receiver is a global object of a class this function does not name:
// the ZSysInterface runtime class (vtable 0x0063BEC0, stored by the constructor at 0x004166AF; the abstract base vtable 0x0063BD78 has a pure-virtual stub there) has `0x00418080` in slot 36 (sets this+0x98 = the argument, `ret 4`), whose empty-engine path (`je 0x004180AD`)
// returns WITHOUT writing EAX, i.e. the original returns the vtable pointer then. So the call goes through the naked thunk C170_CallVt36 that loads ECX = sys, EAX = the vtable pointer exactly
// like the original; the lab mock is a naked pass-through that sometimes returns its entry EAX.
// Global read: 0x006A8C64 (pointer, the test gives it a mock block with a mock vtable). The vtable pointer is read ONCE (as in the original).
// Verified in the function lab (tests/lab/FUN_0042c170.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// mov ecx,obj ; mov eax,vt ; push 0 ; call [eax+0x90] ; ret   -- the original's sequence (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall C170_CallVt36(uint32_t /*obj*/, uint32_t /*vt*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        push 0
        call dword ptr [eax + 0x90]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_0042c170(void* /*self*/, void* /*edx*/) {
    const void* const sys = h2::gp(0x006A8C64);
    const uint32_t vt = h2::rd<uint32_t>(sys, 0);
    return C170_CallVt36(u32(sys), vt);
}

} // namespace h2::impl
