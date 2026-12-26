// ZGEOM vtable slot 106 -- 0x0043C930 -- create an object through vf105 (when the flag test passes) and, if it succeeds, set it up and return it.
//
//   uint32_t __thiscall ZGEOM_vf106(ZGEOM* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);     // RET 0x1C; RETURNS EAX: 0 or the object (ESI)
//
// vt = this.vtable;  if ((uint8_t)this.vf115(0x002000E5)) return 0;      (vtable +0x1CC, 1 stack arg; AL tested; EAX AT THE CALL = the vtable pointer `vt`)
// s = this.vf105(a1, a4, a5, a6, a7);                                    (vtable +0x1A4, 5 stack args: the pushes are a7, a6, a5, a4, a1; the vtable pointer RE-READ after vf115;
//                                                                         EAX AT THE CALL = a1; a2 / a3 are not passed)
// if (a2 != 0 && a3 != 0) s.vf30(a2, a3);                                (s's vtable +0x78, 2 stack args; read BEFORE the null test of s below: s == 0 would crash the original;
//                                                                         EAX at the call = a2; result ignored)
// ref = 0x00424310([0x006A8C64]->0x98, s);                               (__thiscall, 1 stack arg: pointer -> reference; the global is re-read at every use below)
// if (s == 0) return 0;
// if (s->0x8->0x3C & 0x00800000) return 0;                               (`mov ecx,[esi+8]; test dword ptr [ecx+0x3C],0x800000`)
// s.vf82();                                                              (vtable +0x148, no args; result ignored)
// if (!0x00424330(sys98, ref)) return 0;                                 (reference -> object; whole EAX tested)
// s.vf67(1, 0, 0, 0);                                                    (vtable +0x10C, 4 stack args; result ignored)
// if (!0x00424330(sys98, ref)) return 0;
// s.vf67(2, 0, 0, 0);
// if (!0x00424320(sys98, ref)) return 0;
// 0x005BBFA0(s->0x8, 0x00800000, 0);                                     (__thiscall, RET 8; result ignored)
// s.vf83();                                                              (vtable +0x14C, no args; result ignored)
// return 0x00424320(sys98, ref) != 0 ? s : 0;                            (`neg eax ; sbb eax,eax ; and eax,esi`)
//
// EAX AT THE RET: 0 or ESI, both clean (EAX is written by xor / and). The callee-EAX hazards are the results the original USES in full: vf105's result is ESI (a full pointer) and vf115's AL
// decides the first branch. Both are virtual methods of unknown classes that may return without writing EAX, in which case the original's EAX at the call stays: the vtable pointer for vf115
// (so AL = the low byte of the vtable address) and a1 for vf105 (so s = a1). These two calls (and the ignored-result vf30 / vf67 ones are plain) go through naked preload thunks
// (ZGEOM_vf106_CallEax1 / CallEax5); the lab mocks are naked pass-throughs that sometimes return their entry EAX. 0x00424310 / 0x00424330 / 0x00424320 end in 0x004283E0 / 0x00428470 /
// 0x00428400, which write the whole of EAX on every path (`mov eax,[esp+4]` / `xor eax,eax` / `mov eax,[..]`), and 0x00424310's result is only an argument.
// Global read: 0x006A8C64 (g_pSysInterface pointer, used unchecked, five reads).
// Verified in the function lab (tests/lab/ZGEOM_vf106.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// push a ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- ONE stack argument
__declspec(naked) uint32_t __stdcall ZGEOM_vf106_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// FIVE stack arguments (a1 first = pushed last)
__declspec(naked) uint32_t __stdcall ZGEOM_vf106_CallEax5(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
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
void* sys98() { return rdp(h2::gp(0x006A8C64), 0x98); }
} // namespace

uint32_t __fastcall ZGEOM_vf106(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7) {
    const uint32_t vt0 = rd<uint32_t>(self, 0);
    const uint32_t refused = ZGEOM_vf106_CallEax1(slotFn(vt0, 115), bits(self), vt0, 0x002000E5u);
    if ((refused & 0xFFu) != 0u) return 0u;
    const uint32_t vt1 = rd<uint32_t>(self, 0);                        // `mov edx,[esi]`: the vtable pointer re-read
    const uint32_t s = ZGEOM_vf106_CallEax5(slotFn(vt1, 105), bits(self), a1, a1, a4, a5, a6, a7);
    void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(s));
    if (a2 != 0u && a3 != 0u) h2::vcall<uint32_t>(obj, 30, a2, a3);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, sys98(), s);
    if (s == 0u) return 0u;
    if ((rd<uint32_t>(rdp(obj, 0x8), 0x3C) & 0x00800000u) != 0u) return 0u;
    h2::vcall<uint32_t>(obj, 82);
    if (h2::callThis<uint32_t>(0x00424330, sys98(), ref) == 0u) return 0u;
    h2::vcall<uint32_t>(obj, 67, 1u, 0u, 0u, 0u);
    if (h2::callThis<uint32_t>(0x00424330, sys98(), ref) == 0u) return 0u;
    h2::vcall<uint32_t>(obj, 67, 2u, 0u, 0u, 0u);
    if (h2::callThis<uint32_t>(0x00424320, sys98(), ref) == 0u) return 0u;
    h2::callThis<uint32_t>(0x005BBFA0, rdp(obj, 0x8), 0x00800000u, 0u);
    h2::vcall<uint32_t>(obj, 83);
    return (h2::callThis<uint32_t>(0x00424320, sys98(), ref) != 0u) ? s : 0u;
}

} // namespace h2::impl
