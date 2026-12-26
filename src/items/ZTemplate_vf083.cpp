// ZTemplate vtable slot 83 -- 0x004422C0 -- base update (0x00425D50), the global handler [0x006A8C88] (or INT3 when it is null), then a tail jump into vf11.
//
//   uint32_t __thiscall ZTemplate_vf083(ZTemplate* this);    // RET 0; EAX = the EAX of the vf11 target
//
//   thiscall 0x00425D50(this);                   // `jmp 0x00404C80`, plain RET; the callee may return without writing EAX but the result is dead (EAX is overwritten by `mov eax,[g]`)
//   h = [0x006A8C88];                            // g_pInt3Handler (read once, after the call)
//   if (h) h();  else INT3;                      // `call eax` with EAX = h (the original continues after the INT3 as after the call)
//   return this.vf11();                          // `mov eax,[esi]; mov ecx,esi; pop esi; jmp [eax+0x2C]`: tail jump, EAX = vtable pointer at the jump, no stack argument
//
// Slot 11 target (ZTemplate is the only holder, data/vtables_raw.json + the exe): 0x0043B950 = `mov ecx,[ecx+8]; jmp 0x005BB160` (RET 0); not leaky (tools/audit_callee_eax.py).
// EAX AT THE RET: the target's EAX; the tail part is a naked helper (`mov eax,[ecx]; call [eax+0x2C]; ret`) so that EAX = the vtable pointer at the transfer exactly like the original: a target that
// returns without writing EAX hands the vtable pointer back (callee-EAX rule). ECX = this at the transfer, as in the original.
// The handler call goes through a naked helper with EAX = h at the call (like the original), INT3 executed by the helper when h is null.
// Unchecked by the lab: the real callees (0x00425D50 -> 0x00404C80 and vf11 are mocked), the real handler's register clobbering beyond the cdecl set, and the stack depth seen by the vf11 target.
// Verified in the function lab (tests/lab/ZTemplate_vf083.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(naked) uint32_t __stdcall ZTemplate_vf083_Int3Handler(uint32_t h) {
    __asm {
        mov  eax, [esp + 4]
        test eax, eax
        jz   L_int3
        call eax
        ret  4
    L_int3:
        int  3
        ret  4
    }
}
// mov eax,[ecx] ; call [eax+0x2C] ; ret   -- the tail jump through slot 11 (RET 0 target)
__declspec(naked) uint32_t __fastcall ZTemplate_vf083_Tail(void* /*self*/) {
    __asm {
        mov  eax, [ecx]
        call dword ptr [eax + 0x2C]
        ret
    }
}
} // namespace

uint32_t __fastcall ZTemplate_vf083(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00425D50, self);
    ZTemplate_vf083_Int3Handler(h2::g<uint32_t>(0x006A8C88));
    return ZTemplate_vf083_Tail(self);
}

} // namespace h2::impl
