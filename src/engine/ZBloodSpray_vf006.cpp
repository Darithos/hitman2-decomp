// ZBloodSpray vtable slot 6 -- 0x0044AD50 -- load the object from a stream (ZGEOM base reader), and when that succeeds call virtual slot 82 (the init/refresh method).
//   The same function sits in slot 6 of ZBreath, ZMotionBlur and ZParticleBox, and of one more ZSTDOBJ-derived class whose vtable is 0x0063F870 (ctor 0x0042CEE0).
//
//   uint32_t __thiscall ZBloodSpray_vf006(ZBloodSpray* this, void* stream);        // RET 4; EAX: see below
//
// r = 0x0043BC30(this, stream)                (__thiscall, 1 stack arg, ZGEOM_vf006; result in AL tested)
// if (AL(r) == 0)  return r;                   // EAX = the callee's EAX UNCHANGED (all 32 bits; no `mov eax` on this path)
// r82 = this.vf82();                           // call [vtable + 0x148], __thiscall, no stack args; EAX AT THE CALL = r (see below)
// return (r82 & 0xFFFFFF00) | 1;               // `mov al, 1` only writes AL: the upper 24 bits of EAX are the vf82 result's
//
// EAX AT THE RET (checked in the asm of every callee):
//   * 0x0043BC30 writes the whole EAX on every path (`mov eax,[esp+0xc]` runs before its first branch; it ends `mov al,1`), so the real callee always leaves AL = 1
//     and the "AL == 0" return is dead in the game; the lab mock drives it with random upper bits, and it returns the callee's full EAX.
//   * PARTIAL-EAX REVIEW FIX (2026-10-11): the slot-82 target is NOT always a method that writes EAX. The four classes above (ZBloodSpray 0x0042DEE0, ZBreath 0x0042D1F0,
//     ZMotionBlur 0x0042EE60, ZParticleBox 0x0044A360) do write it, but the fifth class (vtable 0x0063F870) has a bare `ret` (0x00404C80) in slot 82: then vf82 returns
//     the EAX it was called with, and the original calls it with EAX = r (the result of 0x0043BC30: `test al,al` does not change EAX and `mov edx,[esi] ; mov ecx,esi`
//     do not touch it). (That fifth class is an intermediate base: its ctor 0x0042CEE0 is only called from the ctors of ZBreath and ZBloodSpray, so its vtable is live only
//     while a derived object is being built or torn down and vf6 is probably never called through it; the thunk keeps the function exact regardless.) A plain C++ vcall returns whatever EAX the compiler held there, so the call goes through a small naked thunk (ZBloodSpray_vf006_CallVf82) that
//     reads the vtable (`mov edx,[ecx]`), loads ECX = this and EAX = r exactly like the original and calls `[edx+0x148]`.
// Verified in the function lab (tests/lab/ZBloodSpray_vf006.cpp), full EAX compared; the slot-82 mock is a naked EAX pass-through (sometimes no write, AL only, AX only, full).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx,self ; mov edx,[ecx] ; mov eax,eaxIn ; call [edx+0x148]   (vtable slot 82, __thiscall without stack arguments; this thunk pops its own 2 dwords)
__declspec(naked) uint32_t __stdcall ZBloodSpray_vf006_CallVf82(void* self, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        call dword ptr [edx + 0x148]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZBloodSpray_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043BC30, self, stream);
    if ((r & 0xFFu) == 0) return r;
    const uint32_t r82 = ZBloodSpray_vf006_CallVf82(self, r);
    return (r82 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
