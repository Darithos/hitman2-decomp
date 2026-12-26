// ZExplosive vtable slot 82 -- 0x00504580 -- call vf62 twice with two different flag pairs, run 0x00455290 on this, then TAIL-JUMP to vf9 (+0x24) of the same object.
//
//   uint32_t __thiscall ZExplosive_vf082(ZExplosive* this);        // no stack argument: the original has no RET n, the tail target is RET 0 (0x0043EDE0); EAX = the target's EAX
//
// this.vf62(0x20, 0);                  // mov eax,[esi]; push 0; push 0x20; call [eax+0xF8]     slot 62 (target RET 8: 0x0043D610); ECX = this; result ignored
// this.vf62(0x10, 0);                  // mov edx,[esi] (RE-READ); push 0; push 0x10; mov ecx,esi; call [edx+0xF8]; result ignored
// callThis(0x00455290, this);          // __thiscall, no stack argument, plain RET; it can return without writing EAX (result ignored: EAX is overwritten below)
// return this.vf9();                   // mov eax,[esi]; mov ecx,esi; pop esi; jmp [eax+0x24]    tail jump, slot 9 (target RET 0: 0x0043EDE0 in the only vtable that holds this thunk)
//
// EAX AT THE RET: the target's. The original enters the target with ECX = this and EAX = the vtable pointer (`mov eax,[esi]` right before the jump, so the vtable is read a third time), a
// target that returns without writing EAX hands that vtable pointer back in bits 8..31 (callee-EAX rule). The last step is a naked thunk (`mov eax,[ecx]; call [eax+0x24]; ret`); the first
// three calls' results are dead. The slot-62 and slot-9 targets of ZExplosive (the only vtable holding this thunk, so `this` is exactly a ZExplosive or an object that uses its vtable) were
// read with tools/audit_callee_eax.py: RET 8 / RET 0, both non-leaky.
// Not checked by the lab: the real targets and 0x00455290 (mocked: its first `mov ecx,[ecx+8]` dereferences a field of this and it may call 0x005BBFA0); one extra return address on the stack
// during the slot-9 target (call instead of jmp); the hook stub must be the plain-jmp one (net pop 0).
// Verified in the function lab (tests/lab/ZExplosive_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(naked) uint32_t __fastcall ZExplosive_vf082_Tail(void* /*self*/) {
    __asm {
        mov  eax, [ecx]
        call dword ptr [eax + 0x24]
        ret
    }
}
} // namespace

uint32_t __fastcall ZExplosive_vf082(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(self, 62, 0x20u, 0u);
    h2::vcall<uint32_t>(self, 62, 0x10u, 0u);
    h2::callThis<uint32_t>(0x00455290, self);
    return ZExplosive_vf082_Tail(self);
}

} // namespace h2::impl
