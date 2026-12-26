// FUN_005f4330 -- 0x005F4330 -- slot 8 of the vtable 0x00661F24 (data ref 0x00661F44): store a1 in the base (0x005F9810) and forward it to the object at this+0x20 when there is one.
//
//   uint32_t __thiscall FUN_005f4330(void* this, uint32_t a1);    // RET 4; vtable data ref only, no direct caller: convention read from the asm (ECX read first, one stack argument)
//
//   r = 0x005F9810(this, a1);                 // __thiscall, RET 4 (read from its asm): [this+0xC] = a1 ; returns a1 in all of EAX (`mov eax,[esp+4]`)
//   o = [this+0x20];                          // re-read after the call
//   if (o) r = o.vf8(a1);                     // call [vt+0x20], one stack argument (the original pushes a1 and does not `add esp`: the callee pops it, RET 4); ECX = o
//   return r;                                 // EAX = a1 when o is null, else whatever the virtual call leaves in EAX
//
// Callee-EAX rule: the virtual call goes through a naked thunk that enters it with EAX = the vtable pointer (`mov eax,[ecx] ; push edi ; call [eax+0x20]`) so a callee that returns without writing
// EAX gives back that pointer exactly like the original. The receiver class at this+0x20 is the 0x006622A0 object (0x005FBDD0 constructs it in 0x005F3EC0); its slot 8 is 0x005FC070 (RET 4,
// then a jump to its slot 6 / RET 4), but a derived class could override it, hence the thunk.
// Verified in the function lab (tests/lab/FUN_005f4330.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,[ecx] ; push a1 ; call [eax+0x20]   (ECX = obj, EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F4330_Call8(void* /*obj*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 20h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005f4330(void* self, void* /*edx*/, uint32_t a1) {
    uint32_t r = h2::callThis<uint32_t>(0x005F9810, self, a1);
    void* o = h2::rdp(self, 0x20);
    if (o) r = F4330_Call8(o, a1);
    return r;
}

} // namespace h2::impl
