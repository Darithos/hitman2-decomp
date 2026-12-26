// ZGROUP vtable slot 167 (also 37 more classes) -- 0x00440D80 -- walk the child list at this+0x50: nodes whose object has class-flag bit 0x100000 get vf167 (+0x29C), the others 0x005BBB50(node, 0);
// then TAIL-JUMP to vtable slot 0 of this.
//
//   uint32_t __thiscall ZGROUP_vf167(void* this);        // no stack argument (the slot-0 target 0x004409E0 is RET 0 in all 38 vtables that hold this thunk); EAX = the target's EAX
//
// for (node = *(this + 0x50); node; node = node->0x60) {
//     obj = node->0x54;
//     flags = obj ? *(uint32_t*)(*(obj + 0xC) + 0x23) : 0x200002;     // unaligned dword at +0x23 of the class-info block; a null object counts as 0x200002 (bit 0x100000 clear)
//     if (flags & 0x100000) obj->vf167();                              // mov edx,[ecx]; call [edx+0x29C]; no argument; result dead
//     else callThis(0x005BBB50, node, 0);                              // __thiscall, 1 stack argument (RET 4); result dead
//     // node->0x60 is read after the call
// }
// return this.vf0();                                                   // mov eax,[edi]; mov ecx,edi; jmp [eax]     tail jump, slot 0 (+0x00), target RET 0
//
// EAX AT THE RET: the target's. The original enters the target with ECX = this and EAX = the vtable pointer (`mov eax,[edi]` right before the jump), a target that returns without writing EAX
// hands that vtable pointer back in bits 8..31 (callee-EAX rule): the tail is a naked thunk (`mov eax,[ecx]; call [eax]; ret`). The results of the loop's calls are dead.
// The 38 vtables that hold this thunk all have 0x004409E0 (RET 0) in slot 0 (other classes have other slot-0 targets: not receivers of this thunk).
// Not checked by the lab: the real callees (mocked); one extra return address on the stack during the tail target; the hook stub must be the plain-jmp one (net pop 0).
// Verified in the function lab (tests/lab/ZGROUP_vf167.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(naked) uint32_t __fastcall ZGROUP_vf167_Tail(void* /*self*/) {
    __asm {
        mov  eax, [ecx]
        call dword ptr [eax]
        ret
    }
}
} // namespace

uint32_t __fastcall ZGROUP_vf167(void* self, void* /*edx*/) {
    void* node = h2::rdp(self, 0x50);
    while (node) {
        void* const obj = h2::rdp(node, 0x54);
        const uint32_t flags = obj ? h2::rd<uint32_t>(h2::rdp(obj, 0xC), 0x23) : 0x200002u;
        if (flags & 0x100000u) h2::vcall<uint32_t>(obj, 167);
        else h2::callThis<uint32_t>(0x005BBB50, node, 0u);
        node = h2::rdp(node, 0x60);
    }
    return ZGROUP_vf167_Tail(self);
}

} // namespace h2::impl
