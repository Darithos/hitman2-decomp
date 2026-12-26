// ZLIGHT vtable slot 139 -- 0x00442DC0 -- ask the object o = g_pSysInterface->0x18A0->0x18 (slot 6) about the light's value obj+0x68 and, when it answers 0 (AL == 0), re-set that value with
// helper 0x005BAA20 using the answer of o's slot 17.
//
//   uint32_t __thiscall ZLIGHT_vf139(ZLIGHT* this);        // plain RET; EAX: see below
//
// obj = *(void**)(this + 8);   v = obj->0x68
// r1 = o.vf6(v);                                          (`call [edx+0x18]`, __thiscall, 1 stack arg (RET 4))
// if ((uint8_t)r1 != 0) return r1;                        (jnz -> `pop esi ; ret`: EAX = the virtual call's result, in full)
// o2 = g_pSysInterface->0x18A0->0x18  (the global pointer is READ AGAIN, then every field again);   obj = *(void**)(this + 8) (read again);   v = obj->0x68 (read again)
// r2 = o2.vf17(v, 0);                                     (`call [edx+0x44]`, 2 stack args: `push 0 ; push v`, RET 8)
// return 0x005BAA20(obj /*ECX*/, r2);                     (__thiscall, 1 stack arg, RET 4; EAX of this callee is the result)
// Callee-EAX: 0x005BAA20 begins with `mov eax,[esp+4]` on every path (full EAX write): a plain call result is the original's EAX. The two virtual calls are on an object of ANY class
// (loaded pointer), and a method may return without writing EAX (or only AL): then the original has the EAX it had at the call, which is v (`mov eax,[eax+0x68]` ... `push eax`),
// and its EDX = the object's vtable. r1 is returned in EAX (and tested with AL), r2 is passed to 0x005BAA20: both calls therefore go through naked thunks that preload ECX, EAX and EDX like
// the original, and the lab mocks are naked pass-throughs that sometimes return their entry EAX unchanged / only AL.
// Global read: 0x006A8C64 (pointer), TWICE (once per sequence), each time unchecked.
// Verified in the function lab (tests/lab/ZLIGHT_vf139.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; mov edx, edxIn ; call fn   -- a __thiscall virtual method with ONE stack argument (RET 4) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZLIGHT_vf139_CallVf6(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 20]       // arg
        mov  ecx, [esp + 12]            // ecxv  (the push moves ESP by 4: the arguments now start at esp+8)
        mov  eax, [esp + 16]            // eaxIn
        mov  edx, [esp + 20]            // edxIn
        call dword ptr [esp + 8]        // fn (the address is read before the return address is pushed)
        ret  20
    }
}
// push 0 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; mov edx, edxIn ; call fn   -- a __thiscall virtual method with TWO stack arguments (RET 8) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZLIGHT_vf139_CallVf17(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 24]       // a2 (pushed first)
        push dword ptr [esp + 24]       // a1 (was at +20, esp moved by 4)
        mov  ecx, [esp + 16]            // ecxv  (the two pushes move ESP by 8: the arguments now start at esp+8)
        mov  eax, [esp + 20]            // eaxIn
        mov  edx, [esp + 24]            // edxIn
        call dword ptr [esp + 12]       // fn
        ret  24
    }
}
uint32_t Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZLIGHT_vf139(void* self, void* /*edx*/) {
    {
        const void* const edx = h2::rdp(h2::gp(0x006A8C64), 0x18A0);
        const uint32_t v = h2::rd<uint32_t>(h2::rdp(self, 8), 0x68);
        const void* const o = h2::rdp(edx, 0x18);
        const uint32_t vt = h2::rd<uint32_t>(o, 0);
        const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x18);
        const uint32_t r1 = ZLIGHT_vf139_CallVf6(fn, Bits(o), v, vt, v);
        if ((r1 & 0xFFu) != 0u) return r1;
    }
    const void* const edx2 = h2::rdp(h2::gp(0x006A8C64), 0x18A0);
    void* const obj = h2::rdp(self, 8);
    const uint32_t v2 = h2::rd<uint32_t>(obj, 0x68);
    const void* const o2 = h2::rdp(edx2, 0x18);
    const uint32_t vt2 = h2::rd<uint32_t>(o2, 0);
    const uint32_t fn2 = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt2)), 0x44);
    const uint32_t r2 = ZLIGHT_vf139_CallVf17(fn2, Bits(o2), v2, vt2, v2, 0u);
    return h2::callThis<uint32_t>(0x005BAA20, obj, r2);
}

} // namespace h2::impl
