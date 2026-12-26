// ZCONTROL vtable slot 186 -- 0x004BFB60 -- (unless this->0x70 == 0x20) send the root window (vf170) message 0x2C0/4=176 with {1, vf188(), 0, GeomRefToPtr(this->0x60)}.
//
//   uint32_t __thiscall ZCONTROL_vf186(ZCONTROL* this);                 // plain RET; EAX: the result of the last virtual call, or the CALLER's EAX on the early exit
//
// if (this->0x70 == 0x20) return <caller's EAX>;                       // EAX is never written on this exit -> `entryEax`
// o2  = this.vf170();                                                  // call [vt+0x2A8]; its vtable pointer is read NOW (EBX = [EDI]) and kept across the later calls
// geom = 0x00424330(g_pSysInterface->0x98 /*ECX*/, this->0x60);        // __thiscall, 1 stack arg (GeomRefToPtr); g_pSysInterface is a global POINTER (read unchecked)
// uint32_t msgA[2] = { <junk ECX>, geom };  0x004BE970(msgA, 0);       // message constructor, RET 4: writes ONLY msgA[0] = 0 (returns its `this`)
// v   = this.vf188();                                                  // call [vt+0x2F0] (the vtable of `this` is re-read)
// uint32_t msgB[1] = { <junk ECX> };        0x004BE970(msgB, v);       // msgB[0] = v
// return o2vt[176](o2, 1, msgB[0], msgA[0], msgA[1]);                  // call [ebx+0x2C0]; the callee pops 4 dwords (RET 0x10), no `add esp` in the original
//
// The stack layout of the original (pushes: geom, junk, [constructor call], junk, [constructor call], 1) makes the callee see (1, v, 0, geom) by value.
// EAX AT THE RET: the result of the last virtual call (o2.vf176 = ZWINDOWS' 0x004BD200, RET 0x10, which writes the full EAX on every path; the window classes' other
// slot-176 targets, ZWinGfxHandler 0x004BC290, also do). The callee-EAX audit of the other results: 0x00424330 -> 0x00428470 writes the full EAX (both paths), vf188 =
// 0x004BFBD0 is `mov eax,[ecx+0x68]` (the only target of the ZCONTROL family), 0x004BE970 is `mov eax,ecx; ... ret 4`. The early exit returns the caller's EAX (`entryEax`).
// Verified in the function lab (tests/lab/ZCONTROL_vf186.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZCONTROL_vf186(void* self, uint32_t entryEax) {
    if (h2::rd<uint32_t>(self, 0x70) == 0x20u) return entryEax;
    void* const o2 = h2::vcall<void*>(self, 170);
    const uint32_t ref = h2::rd<uint32_t>(self, 0x60);
    const void* const sys = h2::gp(0x006A8C64);
    typedef uint32_t(__thiscall * Vf176)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Vf176 vf176 = reinterpret_cast<Vf176>(reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(o2, 0)))[176]);   // EBX = [EDI]: read before the next calls
    const void* const helper = h2::rdp(sys, 0x98);
    const uint32_t geom = h2::callThis<uint32_t>(0x00424330, helper, ref);
    uint32_t msgA[2] = {0u, geom};
    h2::callThis<uint32_t>(0x004BE970, msgA, 0u);
    const uint32_t v = h2::vcall<uint32_t>(self, 188);
    uint32_t msgB[1] = {0u};
    h2::callThis<uint32_t>(0x004BE970, msgB, v);
    return vf176(o2, 1u, msgB[0], msgA[0], msgA[1]);
}

} // namespace h2::impl
