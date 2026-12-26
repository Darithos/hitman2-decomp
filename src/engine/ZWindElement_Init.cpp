// ZWindElement_Init -- 0x004B1350 -- vtable method (data ref 0x0064E8E0): clear this+0x72 and this+0x76, then call slot 16 of the object at this+0x6E with the argument 1.
//
//   uint32_t __thiscall ZWindElement_Init(void* this, uint32_t a, uint32_t b);   // RET 8 (a and b are never read); EAX = whatever the slot-16 call leaves in EAX
//
//   [this+0x72] = 0; [this+0x76] = 0;
//   obj = [this+0x6E];  return obj.vf16(1);        // call [vt+0x40] with ECX = obj, one pushed argument (the callee pops it: the original is balanced), EAX = the vtable pointer at the call
//
// Callee-EAX (R1): the original's EAX at the virtual call is the vtable pointer (`mov eax,[ecx]`) and the receiver is a pointer loaded from memory (any class; the slot-16 target of the
// classes seen, 0x00422730 Delete, returns early without writing EAX when ECX is null): the call goes through a naked preload thunk and its result is returned as it is.
// The pushed-argument count (1) is read from the asm (one `push 1`, no nested call); the slot's RET 4 follows from the original being balanced. No direct caller (vtable only).
// Verified in the function lab (tests/lab/ZWindElement_Init.cpp; slot 16 is a naked EAX pass-through mock). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push a1 ; call [eax+0x40]   -- the virtual call with EAX = the vtable pointer, one stack argument
__declspec(naked) uint32_t __stdcall ZWindElement_Init_VCall16(void* /*obj*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 40h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZWindElement_Init(void* self, void* /*edx*/, uint32_t /*a*/, uint32_t /*b*/) {
    h2::wr<uint32_t>(self, 0x72, 0u);
    h2::wr<uint32_t>(self, 0x76, 0u);
    void* const obj = h2::rdp(self, 0x6E);
    return ZWindElement_Init_VCall16(obj, 1u);
}

} // namespace h2::impl
