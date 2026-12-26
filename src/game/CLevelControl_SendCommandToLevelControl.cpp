// CLevelControl::SendCommandToLevelControl -- 0x005084A0 -- vtable slot 56 of the CLevelControl vtables: forward a message to the level's box object:
// `box = [this+0x6E]; return box->vf72(box, (uint16_t)[this+0x72], a1)`.
//
//   uint32_t __thiscall CLevelControl_SendCommandToLevelControl(void* this, uint32_t a1);   // RET 4; EAX = the virtual call's EAX
//
//   eax = [this+0x6E] ; ecx = zero-extended word [this+0x72] ; edx = [eax]       // vtable read from the box before the pushes
//   push a1 ; push ecx ; push eax ; mov ecx,eax ; call [edx+0x120]                // slot 72: THREE stack arguments (box, id, a1), RET 12 (0x0043E420 in the ZBoxPrimitive family)
//
// Callee-EAX (R1): the result of the vcall is returned and the slot can be any subclass: naked thunk entering with ECX = EAX = the box, EDX = its vtable (the pass-through mock leaks the entry EAX).
// The PS2 twin shows the same shape (`vf(box, box, id, arg)`). No direct caller (vtable slot only).
// Verified in the function lab (tests/lab/CLevelControl_SendCommandToLevelControl.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// eax = obj ; ecx = id ; edx = [eax] ; push p ; push id ; push obj ; mov ecx,obj ; call [edx+0x120]
__declspec(naked) uint32_t __stdcall CLevelControl_SendCommandToLevelControl_Call72(void* /*obj*/, uint32_t /*id*/, uint32_t /*p*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        mov  edx, [eax]
        push dword ptr [esp + 12]
        push ecx
        push eax
        mov  ecx, eax
        call dword ptr [edx + 0x120]
        ret  12
    }
}
} // namespace

uint32_t __fastcall CLevelControl_SendCommandToLevelControl(void* self, void* /*edx*/, uint32_t a1) {
    void* const box = h2::rdp(self, 0x6E);
    const uint32_t id = h2::rd<uint16_t>(self, 0x72);
    return CLevelControl_SendCommandToLevelControl_Call72(box, id, a1);
}

} // namespace h2::impl
