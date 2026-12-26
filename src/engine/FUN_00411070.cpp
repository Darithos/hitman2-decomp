// FUN_00411070 -- 0x00411070 -- vtable method (slot 3 of the class with vtable 0x0063BBFC; data xref 0x0063BC08): send the two messages 0x40002 and 0x40003 to the object at this+4 (vf7, both with a pointer
// to one shared local dword that starts at 0), then clear this+0x80.
//
//   uint32_t __thiscall FUN_00411070(void* this);   // plain RET; EAX = the result of the SECOND vf7 call (callee-EAX, see below)
//
//   uint32_t local = 0;
//   o = this[4];  o.vf7(0x40002, &local);          // call [vt+0x1c], two stack arguments (the callee pops 8); result dead
//   o = this[4];  r = o.vf7(0x40003, &local);      // this[4] is re-read; the SAME local (whatever the first call left in it) is passed again
//   this[0x80] = 0;
//   return r;                                      // EAX at the RET = the second call's result (pop esi / pop ecx do not touch it)
//
// R2: the local is the original's pushed-ECX slot (4 bytes; the first `mov [esp+8],0` clears it). Callee-EAX (R1): EAX at both calls is the vtable pointer (`mov eax,[ecx]` just before the
// push), and the receiver's class is unknown, so each call goes through a naked thunk loading ECX = obj, EAX = vtable like the original; the lab mock sometimes returns without writing
// EAX (so EAX = the vtable pointer comes back). ARITY of vf7 (2 stack args) inferred from the original (no cleanup after the calls).
// Verified in the function lab (tests/lab/FUN_00411070.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push &local ; push msg ; call [eax+0x1c]     (EAX = vtable, ECX = obj)
__declspec(naked) uint32_t __stdcall F070_CallV7(void* /*obj*/, uint32_t /*msg*/, void* /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        call dword ptr [eax + 0x1c]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_00411070(void* self, void* /*edx*/) {
    uint32_t local = 0u;
    F070_CallV7(h2::rdp(self, 4), 0x40002u, &local);
    const uint32_t r = F070_CallV7(h2::rdp(self, 4), 0x40003u, &local);
    h2::wr<uint32_t>(self, 0x80, 0u);
    return r;
}

} // namespace h2::impl
