// ZCONTROL::vf200 -- 0x004BFCC0 -- run vf186() and report success.
//
//   uint32_t __thiscall ZCONTROL_vf200(ZCONTROL* this, uint32_t, uint32_t);                           // RET 8 (both arguments unused); AL = 1, EAX bits 8..31 = see below
//
// x = this.vf186();  return (x & 0xFFFFFF00) | 1;                                                    // `mov al,1` writes only AL: bits 8..31 are the EAX that vf186 left
//
// EAX AT THE RET (partial-EAX review fix, 2026-10-11): the original's last write is `mov al,1`, so EAX bits 8..31 are whatever vf186 left in EAX. vf186 does not always write EAX:
// the slot-186 methods of the ZCONTROL family (0x004BED60 for ZBUTTON / CHM2Button / CHM2ButtonCustom, 0x004BFB60 for ZCONTROL / ZScrollbar / ZScrollArea / ZSlider / CHM2Slider)
// begin with `cmp [esi+0x70],0x20 ; je ret` (0x004BED60 even ends with a bare `ret` there), which hands the CALLER's EAX back. The original calls vf186 with EAX = the vtable pointer
// (`mov eax,[ecx] ; call [eax+0x2E8]`), so on that path bits 8..31 of the result are the vtable pointer's. A plain C++ vcall returns whatever EAX the compiler held (and a `bool`
// return leaves junk too), so the call goes through a small naked thunk (ZCONTROL_vf200_CallVf186) that loads ECX = this and EAX = [this] exactly like the original, and the
// function returns a full uint32_t, no longer a bool.
// Verified in the function lab (tests/lab/ZCONTROL_vf200.cpp), full EAX compared; the vf186 mock is a naked EAX pass-through (sometimes no write, AL only, AX only, full).
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx,self ; mov eax,[ecx] ; call [eax+0x2E8]   (vtable slot 186, __thiscall without stack arguments; this thunk pops its own dword)
__declspec(naked) uint32_t __stdcall ZCONTROL_vf200_CallVf186(void* self) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x2E8]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZCONTROL_vf200(void* self, void* /*edx*/, uint32_t, uint32_t) {
    const uint32_t x = ZCONTROL_vf200_CallVf186(self);
    return (x & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
