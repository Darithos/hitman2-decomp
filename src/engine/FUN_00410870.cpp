// FUN_00410870 -- 0x00410870 -- vtable method (data refs 0x0063BB94, 0x0063BC64): fetch element `idx` of the container object at this+0x10 and call its virtual method 8.
//
//   uint32_t __thiscall FUN_00410870(void* this, uint32_t idx);      // RET 4 (callers: vtable slots only, no direct caller); EAX = the result of the last virtual call, see below
//
//   c = this->0x10;                         // re-read before each use
//   if (!c) return 0;
//   n = c.vf5();                            // call [vt+0x14], no stack argument, EAX at the call = the vtable pointer
//   if (idx > n - 1) return 0;              // UNSIGNED: n == 0 wraps to 0xFFFFFFFF and lets every idx through
//   e = this->0x10.vf12(idx);               // call [vt+0x30], one stack argument, EAX at the call = idx; the result is dereferenced (an object)
//   return e.vf8();                         // call [vt+0x20], no stack argument, ECX = EAX = e at the call; this result stays in EAX
//
// Callee-EAX (R1): the receivers are loaded pointers of unknown classes, so a callee may return without writing EAX. The three calls go through naked thunks that load ECX/EAX/EDX like
// the original (Call5: EAX = vtable, Call12: EAX = idx, Call8: EAX = ECX = e): the n of vf5 is the callee's EAX (the vtable pointer if it leaves EAX alone), and the final EAX is the
// last callee's EAX unchanged (it can be e, or a partial AL write on top of e).
// Verified in the function lab (tests/lab/FUN_00410870.cpp). Not hooked into the game. Slot arities (0 / 1 / 0 stack arguments) are inferred from the call sites (this function's own
// RET 4 balances only so), the receiver classes were not identified.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0x14]
__declspec(naked) uint32_t __stdcall F870_Call5(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 14h]
        ret  4
    }
}
// mov ecx,obj ; mov edx,[ecx] ; mov eax,idx ; push eax ; call [edx+0x30]
__declspec(naked) void* __stdcall F870_Call12(void* /*obj*/, uint32_t /*idx*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push eax
        call dword ptr [edx + 30h]
        ret  8
    }
}
// mov edx,[eax] ; mov ecx,eax ; call [edx+0x20]     (EAX = e at the call)
__declspec(naked) uint32_t __stdcall F870_Call8(void* /*e*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  edx, [eax]
        mov  ecx, eax
        call dword ptr [edx + 20h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00410870(void* self, void* /*edx*/, uint32_t idx) {
    void* c = h2::rdp(self, 0x10);
    if (!c) return 0u;
    const uint32_t n = F870_Call5(c);
    if (idx > n - 1u) return 0u;
    c = h2::rdp(self, 0x10);
    void* e = F870_Call12(c, idx);
    return F870_Call8(e);
}

} // namespace h2::impl
