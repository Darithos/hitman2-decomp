// ZGEOM vtable slot 107 -- 0x0043CA60 -- forward a 5-argument request: straight to vf105 when the engine object has its flag set, otherwise through the request object a1.
//
//   uint32_t __thiscall ZGEOM_vf107(ZGEOM* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);     // RET 0x14; RETURNS EAX: see below
//
// sys98 = [0x006A8C64]->0x98;  r = 0x004246B0(sys98);       (__thiscall, no stack args: `mov eax,[ecx+0x5D23] ; test ; setnz al ; ret`: AL = ([sys98+0x5D23] != 0), upper bits = the dword's)
// vt = this.vtable;                                         (`mov edx,[esi]` AFTER the call, BEFORE the branch; the vtable is not re-read in the branch below)
// if (AL(r) != 0) return this.vf105(a1, a3, a4, 0, a5);     (vtable +0x1A4, 5 stack args; EAX AT THE CALL = a3 (the last `mov eax,[esp+..]` before the pushes))
// x = this.vf9();                                           (vtable +0x24, no args; the vtable `vt` loaded above; EAX AT THE CALL = r)
// if (x == 0) return 0;                                     (EAX = x = 0: `test eax,eax ; jnz` then `ret`)
// t = a4 ? a4 : this->0x4;
// q = a1.vf159(t, a2, *(uint32_t*)(this->0xC + 0x23), 0, 1);   (a1's vtable +0x27C, 5 stack args; the dword at +0x23 of the object this->0xC is unaligned; EAX AT THE CALL = a2)
// if (q == 0) return q;                                     (EAX = EDI = q)
// if ((uint8_t)this.vf104(q, a3)) return 0;                 (vtable +0x1A0 of this (the vtable pointer is RE-READ here), 2 stack args; AL tested; EAX AT THE CALL = a3)
// return q;
//
// EAX AT THE RET (callee-EAX): vf105 / vf159 / vf104 / vf9 are virtual methods of unknown classes (this's hierarchy, or whatever a1 is) that may return without writing EAX, in which case
// the original's EAX at the call stays: a3 / a3 / a2 / r (derived above). All four calls therefore go through naked preload thunks (ZGEOM_vf107_CallEax0 / 2 / 5); the lab mocks are naked
// pass-throughs that sometimes return their entry EAX unchanged. The vf105 result is returned in full; the vf159 result q is a full pointer (EDI) returned in full; vf104 only matters in AL;
// the x == 0 exit returns 0 (a zero EAX). 0x004246B0's result r is not returned (only AL is tested, then the whole of r is the EAX at the vf9 call).
// Global read: 0x006A8C64 (g_pSysInterface pointer, used unchecked, read once, FIRST).
// Verified in the function lab (tests/lab/ZGEOM_vf107.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with NO stack arguments
__declspec(naked) uint32_t __stdcall ZGEOM_vf107_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- TWO stack arguments (a1 is the first C argument = pushed last)
__declspec(naked) uint32_t __stdcall ZGEOM_vf107_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
// FIVE stack arguments (a1 first)
__declspec(naked) uint32_t __stdcall ZGEOM_vf107_CallEax5(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    __asm {
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        mov  edx, [esp + 24]
        mov  ecx, [esp + 28]
        mov  eax, [esp + 32]
        call edx
        ret  32
    }
}
uint32_t slotFn(uint32_t vt, unsigned slot) {
    return rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4);
}
uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZGEOM_vf107(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    void* const sys98 = rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x004246B0, sys98);
    const uint32_t vt = rd<uint32_t>(self, 0);                         // `mov edx,[esi]` after the call, before the branch
    if ((r & 0xFFu) != 0u) {
        // push order a5, 0, a4, a3, a1 -> C arguments (a1, a3, a4, 0, a5); EAX = a3
        return ZGEOM_vf107_CallEax5(slotFn(vt, 105), bits(self), a3, a1, a3, a4, 0u, a5);
    }
    const uint32_t x = ZGEOM_vf107_CallEax0(slotFn(vt, 9), bits(self), r);
    if (x == 0u) return 0u;
    const uint32_t t = (a4 != 0u) ? a4 : rd<uint32_t>(self, 0x4);
    const uint32_t dw = rd<uint32_t>(rdp(self, 0xC), 0x23);
    const void* const req = reinterpret_cast<const void*>(static_cast<uintptr_t>(a1));
    const uint32_t reqVt = rd<uint32_t>(req, 0);
    const uint32_t q = ZGEOM_vf107_CallEax5(slotFn(reqVt, 159), a1, a2, t, a2, dw, 0u, 1u);
    if (q == 0u) return q;
    const uint32_t vt2 = rd<uint32_t>(self, 0);                        // re-read: `mov edx,[esi]`
    const uint32_t ok = ZGEOM_vf107_CallEax2(slotFn(vt2, 104), bits(self), a3, q, a3);
    if ((ok & 0xFFu) != 0u) return 0u;
    return q;
}

} // namespace h2::impl
