// ZMovementGuide_GetAnims -- 0x0045B020 -- (vtable slot 8 of the ZMovementGuide vtable 0x00646758; direct caller 0x0052C853) run the base-class lookup 0x00458F70, then ask this
// (virtual slot 22) for the resource named by the string at 0x00686088 and keep the answer at this+0x470.
//
//   uint32_t __thiscall ZMovementGuide_GetAnims(void* this);    // plain RET, no stack argument; EAX = the result of the virtual call (the same value that is stored)
//
//   0x00458F70(this);                                  // __thiscall, no stack argument, plain RET (1292 bytes); its result is dead (EAX is overwritten by `mov eax,[esi]`)
//   r = this.vf22(0x00686088);                         // `mov eax,[esi] ; push 0x686088 ; mov ecx,esi ; call [eax+0x58]`: ONE stack argument (nothing cleans it up in the caller, so the target ends in RET 4);
//                                                      // the vtable is read AFTER the 0x00458F70 call. ZMovementGuide's own slot 22 is 0x004583C0 (`mov ecx,[ecx+4] ; mov eax,[ecx] ; jmp [eax+0x338]`)
//   [this+0x470] = r;  return r;
//
// Callee-EAX: the virtual call's result reaches EAX and a subclass may override the slot, so the call goes through a naked thunk that enters the callee with the original's EAX =
// the vtable pointer (`mov eax,[esi]`); the lab mock is a naked pass-through that sometimes returns its entry EAX.
// Verified in the function lab (tests/lab/ZMovementGuide_GetAnims.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,[ecx] ; push 0x686088 ; call [eax+0x58]   (ECX = this, EAX = the vtable pointer at the call, the callee pops the argument)
__declspec(naked) uint32_t __stdcall GetAnims_Call58(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 686088h
        call dword ptr [eax + 58h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZMovementGuide_GetAnims(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00458F70, self);
    const uint32_t r = GetAnims_Call58(self);
    h2::wr<uint32_t>(self, 0x470, r);
    return r;
}

} // namespace h2::impl
