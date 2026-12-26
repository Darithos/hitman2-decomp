// FUN_00486170 -- 0x00486170 -- zpathfinderblocker.cpp (module guess): when the owned object [this+4] exists, copy three dwords of its sub-object
// [[this+4]+8] into *out (0x005BCC50) and hand out to the object's virtual slot 34. A virtual method (tables 0x0065E66C / 0x0065E670 / 0x0065E674 /
// 0x0065E69C hold it; no direct caller), census r1225 (no Ghidra function).
//
//   uint32_t __thiscall FUN_00486170(void* this, void* out);      // RET 4; reads ECX first (this, kept in EDI)
//
//   o = [this+4] ; if (!o) return 0 ;                              // EAX = the loaded 0
//   0x005BCC50([o+8], out) ;                                       // __thiscall, RET 4 (reads ECX first): out[0..2] = [ecx+0x30], +0x34, +0x38
//   o = [this+4] ; return o->vf34(out) ;                           // RE-READ after the call; call [[o]+0x88] with EAX = [o] (the vtable)
// Slot 34 (+0x88) of the object [this+4]: receiver unknown slot 34 (the owner field's class is not identified). Pops 4: the frame balances only
// so (after it: pop esi / pop edi / ret 4, nothing else on the stack).
// EAX AT THE RET: 0 on the null path; else slot 34's EAX. Callee-EAX rule: the call goes through a naked preload thunk that enters the slot with
// EAX = the vtable pointer [o], as the original (`mov eax,[ecx] ; call [eax+0x88]`), so a slot that returns without writing EAX hands back the same value.
// Verified in the function lab (tests/lab/FUN_00486170.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __thiscall o->vf34(out) entered with EAX = [o] (the original's EAX at the call)
__declspec(naked) uint32_t __fastcall FUN_00486170_V34(void* /*o*/, void* /*edx*/, void* /*out*/) {
    __asm {
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 4]
        call dword ptr [eax + 0x88]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00486170(void* self, void* /*edx*/, void* out) {
    void* o = h2::rdp(self, 4);
    if (!o) return 0u;
    h2::callThis<uint32_t>(0x005BCC50, h2::rdp(o, 8), out);
    return FUN_00486170_V34(h2::rdp(self, 4), nullptr, out);
}

} // namespace h2::impl
