// ZScrollbar vtable slot 83 -- 0x004BFE00 -- base update (0x004BF300), then vf210(this->0xB0), then a tail jump into vf205.
//
//   uint32_t __thiscall ZScrollbar_vf083(ZScrollbar* this);    // RET 0; EAX = the EAX of the vf205 target
//
//   thiscall 0x004BF300(this);                                  // plain RET, result dead (EAX is reloaded by `mov eax,[esi]` at once)
//   this.vf210(this->0xB0);                                     // `mov ecx,[esi+0xB0]; mov eax,[esi]; push ecx; mov ecx,esi; call [eax+0x348]`: the field and the vtable are read AFTER 0x004BF300; EAX = vtable at the call
//   return this.vf205();                                        // `mov edx,[esi]; mov ecx,esi; pop esi; jmp [edx+0x334]`: tail jump, EAX at the jump = vf210's EAX
//
// Targets (data/vtables_raw.json, exe bytes): ZScrollbar is the only holder of this function; slot 210 = 0x004C0230 (RET 4), slot 205 = 0x004C01C0 (RET 0); neither is leaky
// (tools/audit_callee_eax.py), 0x004BF300 is a plain-RET thiscall. Even so the tail part is a naked helper that keeps the original's register flow: EAX = vtable at the vf210 call and
// vf210's EAX (never touched in between) at the vf205 call; a vf205 target that returned without writing EAX would hand that back, as the original does. The helper is the original's
// instruction stream after the first call (ESI = this across the vf210 call, `pop esi` before the final transfer so the callee sees the caller's ESI like in the original; the jump is a
// call followed by `ret`, the target pops no arguments).
// Unchecked by the lab: the real callees (mocked) and the stack depth seen by the vf205 target (one extra return address: not observable).
// Verified in the function lab (tests/lab/ZScrollbar_vf083.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(naked) uint32_t __fastcall ZScrollbar_vf083_Tail(void* /*self*/) {
    __asm {
        push esi
        mov  esi, ecx
        mov  ecx, [esi + 0xB0]
        mov  eax, [esi]
        push ecx
        mov  ecx, esi
        call dword ptr [eax + 0x348]
        mov  edx, [esi]
        mov  ecx, esi
        pop  esi
        call dword ptr [edx + 0x334]
        ret
    }
}
} // namespace

uint32_t __fastcall ZScrollbar_vf083(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x004BF300, self);
    return ZScrollbar_vf083_Tail(self);
}

} // namespace h2::impl
