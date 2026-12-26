// FUN_005cc8f0 -- 0x005CC8F0 -- height of a subtree in the zrunmatposanim.cpp node tree (vtable 0x0065F6F4 slot 7 points here, and it calls itself through that slot; sentinel = the dword at this+8;
// node layout +4 first child, +8 second child): starting at `node` (or at this+4, the root, when the argument is 0) it returns 1 + max(height of the first child, height of the second child), a
// child that is the sentinel counting 0 (the counters start at 1 and a real child gives `this.vf7(child) + 1`).
//
//   uint32_t __thiscall FUN_005cc8f0(void* this, void* node);       // RET 4
//   EAX AT THE RET: the larger of the two counters (signed compare), fully written (mov eax,edi / mov eax,ebx).
//
// Virtual calls (`mov edx,[esi] ; push eax ; mov ecx,esi ; call [edx+0x1C]`): receiver = this, slot 7 of the vtable 0x0065F6F4 (stored by the destructor body 0x005CCF70) = 0x005CC8F0 itself (RET 4);
// each call re-reads [this] (the second one reloads the vtable pointer after the first call), one stack argument, popped by the callee, nothing left over (rule (m): receiver family = this class, slot 7 pops 4).
// Convention from the asm (ECX read first, RET 4, one stack argument); no direct caller (vtable only).
// Verified in the function lab (tests/lab/FUN_005cc8f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005cc8f0(void* self, void* /*edx*/, void* node) {
    using h2::rd;
    uint32_t ebp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node));
    if (ebp == 0) ebp = rd<uint32_t>(self, 4);
    const void* const nodeP = reinterpret_cast<const void*>(static_cast<uintptr_t>(ebp));
    const uint32_t first = rd<uint32_t>(nodeP, 4);
    int32_t ebx = 1;
    int32_t edi = 1;
    if (first != rd<uint32_t>(self, 8)) ebx = static_cast<int32_t>(h2::vcall<uint32_t>(self, 7, first)) + 1;      // vtable 0x0065F6F4 slot 7
    ebp = rd<uint32_t>(nodeP, 8);
    if (ebp != rd<uint32_t>(self, 8)) edi = static_cast<int32_t>(h2::vcall<uint32_t>(self, 7, ebp)) + 1;
    return static_cast<uint32_t>(ebx < edi ? edi : ebx);
}

} // namespace h2::impl
