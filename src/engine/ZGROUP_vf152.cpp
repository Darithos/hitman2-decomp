// ZGROUP vtable slot 152 (also 37 more classes) -- 0x00440610 -- walk the child list at this+0x50 calling vf152 on each node's object, then TAIL-JUMP to vf153 (+0x264) of this.
//
//   uint32_t __thiscall ZGROUP_vf152(void* this);        // no stack argument (the tail target 0x00440650 is RET 0 in all 38 vtables); EAX = the target's EAX
//
// node = *(this + 0x50);
// while (callThis(0x00429240, node)) {                 // __thiscall, ECX = node (null allowed), plain RET; returns 0/1 (writes the whole EAX); only the zero/non-zero result matters
//     node->0x54->vf152();                             // mov ecx,[esi+0x54]; mov eax,[ecx]; call [eax+0x260]  (no argument; result dead: the next call overwrites EAX)
//     node = node->0x60;                               // next sibling (loaded after the call)
// }
// return this.vf153();                                 // mov edx,[edi]; mov ecx,edi; jmp [edx+0x264]  (tail jump, slot 153, target RET 0)
//
// EAX AT THE RET: the target's. The original enters the target with EAX = 0 (the loop only exits when the last 0x00429240 call returned exactly 0: `test eax,eax; jz`), ECX = this and
// EDX = the vtable pointer ([edi] is read after the loop, once), so a target that returns without writing EAX hands back 0. The tail is a naked thunk that loads EAX = 0 and EDX = [ecx]
// and calls through the slot. The vf152 call on the node object has an unknown receiver class but its result is dead. The tail target 0x00440650 (RET 0) is the same in the 38 vtables that
// hold this thunk (the other slot-153 targets 0x00422540 / 0x0042C3A0 / ... belong to classes that do not).
// Not checked by the lab: the real callees (mocked); one extra return address on the stack during the tail target; the hook stub must be the plain-jmp one (net pop 0).
// Verified in the function lab (tests/lab/ZGROUP_vf152.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(naked) uint32_t __fastcall ZGROUP_vf152_Tail(void* /*self*/) {
    __asm {
        mov  edx, [ecx]
        xor  eax, eax
        call dword ptr [edx + 0x264]
        ret
    }
}
} // namespace

uint32_t __fastcall ZGROUP_vf152(void* self, void* /*edx*/) {
    void* node = h2::rdp(self, 0x50);
    while (h2::callThis<uint32_t>(0x00429240, node) != 0u) {
        h2::vcall<uint32_t>(h2::rdp(node, 0x54), 152);
        node = h2::rdp(node, 0x60);
    }
    return ZGROUP_vf152_Tail(self);
}

} // namespace h2::impl
