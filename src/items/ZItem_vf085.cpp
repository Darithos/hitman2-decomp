// ZItem vtable slot 85 -- 0x00473C10 -- two virtual refresh calls on this, then (unless one of the two list sub-objects reports a non-zero result) a virtual tail call that is ours.
//
//   uint32_t __thiscall ZItem_vf085(ZItem* this);      // plain RET, no stack args; EAX = see below
//
//   this.vf190();                                       // vtable +0x2F8, no args (target RET 0 in every class that holds this function), result ignored
//   this.vf189();                                       // vtable +0x2F4, no args (RET 0), result ignored
//   r = [this+0x74].vf5();                              // vtable +0x14, no args (the receiver's slot-5 target is RET 0; only the whole EAX is tested)
//   if (r != 0) return r;                               // EAX = r (the callee's full EAX: `test eax,eax; jnz` then `pop esi; ret`)
//   r = [this+0x78].vf5();                              // same call on the second sub-object
//   if (r != 0) return r;
//   tail: eax = [this]; ecx = this; jmp [eax+0x2E0]     // this.vf184(): tail call, the target pops its own (0) stack args and its EAX is ours
//
// EAX AT THE RET: the non-zero slot-5 result, or the tail target's EAX. The tail call is a naked thunk (a C++ vcall cannot choose EAX): it loads ECX = this and EAX = the vtable pointer
// ([this]) exactly like the original, then `call [eax+0x2E0]`: the slot-184 targets include 0x00404C80 (a bare RET: ZItemAmmo's vtable) which hands the preloaded EAX (the vtable pointer) back, and
// 0x004731A0 / 0x004BEC10 / ... in other classes (statically flagged as partial-EAX writers, tools/audit_callee_eax.py machinery). Classes that hold this function (data/vtables_raw.json): ZItem
// (slot 184 -> 0x004738D0 RET 0), ZItemButton (0x004738D0 RET 0), ZItemAmmo (0x00404C80 RET 0); no other vtable holds 0x00473C10, so the tail target's pop count is 0 (the original's own RET is plain).
// The slot-5 results (64 classes: none can return without writing EAX per the static audit) are tested whole, so a plain vcall is faithful. The slot-190 / slot-189 results are ignored
// (EAX is overwritten by the next load), the MSVC register state EDX is whatever the callee leaves (not an input of any target in the family).
// Unchecked by the lab: the real targets' register use (only ECX and EAX are inputs of the callees listed above, EDX is never read before being written).
// Verified in the function lab (tests/lab/ZItem_vf085.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,this ; mov eax,[ecx] ; call [eax+0x2E0] ; ret 4   (stdcall: one argument, the object) -- the original's `mov eax,[esi]; mov ecx,esi; pop esi; jmp [eax+0x2e0]`
__declspec(naked) uint32_t __stdcall ZItem_vf085_Tail(void* /*self*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x2E0]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZItem_vf085(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(self, 190);
    h2::vcall<uint32_t>(self, 189);
    uint32_t r = h2::vcall<uint32_t>(h2::rdp(self, 0x74), 5);
    if (r != 0u) return r;
    r = h2::vcall<uint32_t>(h2::rdp(self, 0x78), 5);
    if (r != 0u) return r;
    return ZItem_vf085_Tail(self);
}

} // namespace h2::impl
