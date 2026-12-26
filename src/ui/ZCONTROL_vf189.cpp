// ZCONTROL::vf189 -- 0x004BF6B0 -- vf170().vf180(this) (the object vf170 returns is not checked for null).
//
//   uint32_t __thiscall ZCONTROL_vf189(ZCONTROL* this);                                               // RET; RETURNS the result of the vf180 call (EAX passes straight through)
//
// r = this.vf170();  return r.vf180(this);
//
// EAX AUDIT: the last instruction before RET is the vf180 call (the POP ESI does not touch EAX). Callers read EAX.
// PARTIAL-EAX REVIEW FIX (2026-10-11): vf180 of the receiver r can return WITHOUT writing EAX. r is a window object (vf170 = 0x004B9180 returns `this` or the cached root window
// [this+0x5C]); the vtables of ZWINGROUP (0x0064EF70) and ZPANEL (0x00651128) hold a bare `ret 4` (0x0047E340) in slot 180, which hands the CALLER's EAX back. The original calls
// vf180 with EAX = r (`mov edx,[eax] ; push esi ; mov ecx,eax ; call [edx+0x2D0]`: EAX is still the vf170 result), so its own result can be r itself. A plain C++ vcall returns
// whatever EAX the compiler held, so the second call goes through a small naked thunk (ZCONTROL_vf189_CallVf180) that reads the vtable of r, loads ECX = EAX = r, pushes `this`
// and calls `[vtable+0x2D0]` exactly like the original. The first call (vf170) needs no thunk: its target in every vtable that holds this function is 0x004B9180, which writes
// EAX (`mov eax,esi` / `mov eax,[esi+0x5C]`) on every path.
// Verified in the function lab (tests/lab/ZCONTROL_vf189.cpp), full EAX compared; the vf180 mock is a naked EAX pass-through (sometimes no write, AL only, AX only, full).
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
// mov eax,obj ; mov edx,[eax] ; push arg ; mov ecx,eax ; call [edx+0x2D0]   (vtable slot 180, __thiscall with ONE stack argument; this thunk pops its own 2 dwords)
__declspec(naked) uint32_t __stdcall ZCONTROL_vf189_CallVf180(void* obj, const void* arg) {
    __asm {
        mov  eax, [esp + 4]
        mov  edx, [eax]
        push dword ptr [esp + 8]
        mov  ecx, eax
        call dword ptr [edx + 0x2D0]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZCONTROL_vf189(void* self, void* /*edx*/) {
    void* const r = h2::vcall<void*>(self, 170);
    return ZCONTROL_vf189_CallVf180(r, self);
}

} // namespace h2::impl
