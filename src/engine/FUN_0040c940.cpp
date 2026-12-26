// FUN_0040c940 -- 0x0040C940 -- delete the object held at this+0xC (through its scalar deleting destructor, slot 0) and clear the field.
//
//   uint32_t __thiscall FUN_0040c940(void* this);         // RET (no stack arguments); data reference at 0x0063B890 (vtable slot 2) and the tail jump of FUN_0040ca50
//
//   obj = this->0x0C;
//   if (obj) obj->vf0(1);                                  // `mov eax,[ecx]; push 1; call [eax]`: ECX = obj, one stack argument (the callee pops it: RET 4)
//   this->0x0C = 0;
//   return EAX;                                            // see below
//
// EAX AT THE RET (callee-EAX rule): nothing writes EAX except the call. obj != 0: EAX = the slot-0 callee's EAX; the original loaded EAX = the vtable pointer ([obj]) right before
//   the call, so a destructor that leaves EAX alone (or only writes AL) hands the vtable pointer back. The call therefore goes through the naked thunk VCall0Del that loads
//   ECX = obj and EAX = vtable like the original. obj == 0: EAX = the caller's EAX unchanged (`uint32_t entryEax`, the hook stub passes it in EDX).
// Arity of the slot-0 callee: RET 4 (pinned by the original itself: it pops nothing after the call and `pop esi; ret` would break otherwise).
// Verified in the function lab (tests/lab/FUN_0040c940.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; mov eax, [ecx] ; push 1 ; call [eax]     (the original's sequence; returns the callee's EAX)
__declspec(naked) uint32_t __stdcall FUN_0040c940_VCall0Del(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        call dword ptr [eax]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_0040c940(void* self, uint32_t entryEax) {
    uint32_t eax = entryEax;
    void* const obj = h2::rdp(self, 0x0C);
    if (obj) eax = FUN_0040c940_VCall0Del(obj);
    h2::wr<uint32_t>(self, 0x0C, 0u);
    return eax;
}

} // namespace h2::impl
