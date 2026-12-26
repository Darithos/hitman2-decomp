// ZWINDOW::vf083 -- 0x004C4030 -- run the ZGEOM part (0x0043E670), then call a few virtual methods of this window's owner object (vtable +0x2A8) to update it.
//
//   uint32_t __thiscall ZWINDOW_vf083(ZWINDOW* this);                        // plain RET (no stack args); EAX = the last value computed, see below
//
// 0x0043E670(this)                       (__thiscall, no stack args, result ignored)
// mgr = this.vf170()                     (vtable +0x2A8; the owner/manager object -- name is a guess)
// if (mgr == 0) return this.vf127(1);    (vtable +0x1FC, one stack arg; EAX = its result)
// ci = this.vf9()->[+0x0C];  (vtable +0x24; the parent object)       the dword at ci+0x23 (unaligned!) is compared with 0x0010002E
// if (dword[ci+0x23] != 0x0010002E) this.vf170()->vf155(this, 0, 1);   (vtable +0x26C of the manager; result ignored)
// o = dword[this+8]                      (re-read AFTER the vf155 call: the manager may change what it points at / the flags)
// if (dword[o+0x3C] & 0x800) return o;   EAX at that ret is `mov eax,[esi+8]`: the POINTER o
// v = this.vf177();                      (vtable +0x2C4)
// if (v == 0) return 0;                  (EAX = v = 0)
// return this.vf170()->vf180(v);         (vtable +0x2D0 of the manager, one stack arg; EAX = its result)
// The vtable of `this` is re-read at every virtual call (as the original does). No null checks: the original dereferences the vf9 result and the manager unconditionally.
//
// EAX AT THE vf180 CALL (HOOKED in the played set; fixed 2026-10-11): the original reaches the last `CALL [EDX+0x2D0]` with EAX = the manager (`MOV EAX,[ESI]` / `CALL [EAX+0x2A8]` leaves the
// vf170 result in EAX, `MOV EDX,[EAX]` / `MOV ECX,EAX` keep it), and that call is the last instruction that writes EAX. The manager is whatever object this window's id resolves to
// (statically unknown), and a vf180 that returns without writing EAX completely hands the manager pointer back. A plain C++ vcall returns whatever EAX the compiler had, so that call goes through
// a small naked thunk (ZWINDOW_vf083_CallMgrVf180) that loads ECX = EAX = manager, reads its vtable into EDX and pushes the argument, exactly like the original.
// The other virtual calls need no preload: `this` is always a ZWINDOW (0x004C4030 sits only in the ZWINDOW vtable) whose slots 170 / 177 / 127 / 9 (0x004C4220, 0x004C3F70, 0x004C3FB0, 0x0043EDE0)
// write EAX completely, and the vf155 result is overwritten by the next `MOV EAX,[ESI+8]`.
// Verified in the function lab (tests/lab/ZWINDOW_vf083.cpp), full EAX compared; the manager's vf180 mock is a naked EAX pass-through that sometimes writes no / only the low byte of EAX.
// (MSVC 2022 /O2 happens to keep EAX = manager across a plain `vcall` here -- it loads the vtable into EDX -- so the lab does not fail on a plain call by itself; the thunk makes the
// result independent of code generation. A deliberately wrong preload, e.g. EAX = the vtable pointer, does fail the lab.)
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, mgr ; mov eax, ecx ; mov edx, [eax] ; push v ; call [edx + 0x2D0]   (vtable slot 180, __thiscall, one stack argument, RET 4; this thunk pops its own two dwords)
__declspec(naked) uint32_t __stdcall ZWINDOW_vf083_CallMgrVf180(void* mgr, uint32_t v) {
    __asm {
        push dword ptr [esp + 8]                            // v
        mov  ecx, [esp + 8]                                 // mgr
        mov  eax, ecx
        mov  edx, [eax]
        call dword ptr [edx + 0x2D0]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZWINDOW_vf083(void* self, void* /*edx*/) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::callThis<void>(0x0043E670, self);
    void* const mgr = h2::vcall<void*>(self, 170);
    if (mgr == nullptr) return h2::vcall<uint32_t>(self, 127, 1u);
    void* const parent = h2::vcall<void*>(self, 9);
    const void* const ci = h2::rdp(parent, 0x0C);
    if (h2::rd<uint32_t>(ci, 0x23) != 0x0010002Eu) {
        void* const mgr2 = h2::vcall<void*>(self, 170);
        h2::vcall<void>(mgr2, 155, me, 0u, 1u);
    }
    void* const o = h2::rdp(self, 0x08);
    if (h2::rd<uint32_t>(o, 0x3C) & 0x0800u) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o));
    const uint32_t v = h2::vcall<uint32_t>(self, 177);
    if (v == 0u) return 0u;
    void* const mgr3 = h2::vcall<void*>(self, 170);
    return ZWINDOW_vf083_CallMgrVf180(mgr3, v);
}

} // namespace h2::impl
