// ZSlider vtable slot 196 -- 0x004C34D0 -- key handler: message 0x102 calls this.vf210(-this->0xB0f), message 0x103 calls this.vf210(this->0xB0), both return (result & 0xFFFFFF00) | 1;
// any other message tail-jumps to 0x004BFBE0 (ZCONTROL_vf196).
//
//   uint32_t __thiscall ZSlider_vf196(ZSlider* this, uint32_t msg);                // RET 4 (own `ret 4` / the jump target's RET 4)
//
//   if (msg == 0x102) { r = this.vf210(-(float)this[0xB0]); return (r & 0xFFFFFF00) | 1; }     // FLD m32 ; FCHS ; FSTP m32 into the pushed slot; slot 0x348/4 = 210
//   if (msg == 0x103) { r = this.vf210(this[0xB0] /*raw dword*/); return (r & 0xFFFFFF00) | 1; }
//   return 0x004BFBE0(this, msg);                                                  // tail call, one stack argument
//
// EAX AT THE RET: after the vf210 calls the original does `mov al,1`, so bits 8..31 of EAX are the callee's. vf210 (ZSlider_vf210 0x004C3590, `ret 4` early path after FNSTSW AX, otherwise
// `jmp [eax+0x34c]`) can return WITHOUT writing all of EAX, so the EAX it is entered with matters: 0x102: EAX = the vtable pointer (`mov eax,[ecx]`); 0x103: EAX = the dword at +0xB0 (`mov eax,[ecx+0xb0]`).
// Both calls go through a naked thunk that loads EAX like the original (ZSlider_vf196_VCallEax1). The 0x004BFBE0 tail path starts with `mov eax,[esp+4]` and ends in `xor al,al` after
// its own calls: it never returns the caller's EAX, a plain call is exact.
// Verified in the function lab (tests/lab/ZSlider_vf196.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, obj ; mov edx, [obj] ; mov eax, eaxIn ; push a1 ; call [edx + slot*4]    (ONE stack argument, EAX preloaded with eaxIn)
__declspec(naked) uint32_t __stdcall ZSlider_vf196_VCallEax1(void* obj, uint32_t slot, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        mov  edx, [edx + eax * 4]
        push dword ptr [esp + 16]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// returns the bits of -(float)*p : fld m32 ; fchs ; fstp m32
__declspec(naked) uint32_t __stdcall ZSlider_vf196_NegBits(const void* p) {
    __asm {
        mov  ecx, [esp + 4]
        fld  dword ptr [ecx]
        fchs
        sub  esp, 4
        fstp dword ptr [esp]
        pop  eax
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZSlider_vf196(void* self, void* /*edx*/, uint32_t msg) {
    if (msg == 0x102u) {
        const uint32_t vt = rd<uint32_t>(self, 0);
        const uint32_t arg = ZSlider_vf196_NegBits(static_cast<const uint8_t*>(self) + 0xB0);
        const uint32_t r = ZSlider_vf196_VCallEax1(self, 210, vt, arg);
        return (r & 0xFFFFFF00u) | 1u;
    }
    if (msg == 0x103u) {
        const uint32_t v = rd<uint32_t>(self, 0xB0);
        const uint32_t r = ZSlider_vf196_VCallEax1(self, 210, v, v);
        return (r & 0xFFFFFF00u) | 1u;
    }
    return h2::callThis<uint32_t>(0x004BFBE0, self, msg);
}

} // namespace h2::impl
