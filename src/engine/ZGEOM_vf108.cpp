// ZGEOM vtable slot 108 -- 0x0043CB00 -- "create a geometry object" helper: when the engine says resources are disabled (0x004246B0) forward to vf106; otherwise create the object with vf107,
// optionally call vf30 on it, register it (GeomPtrToRef) and, if it is not already flagged 0x800000, run the create/attach sequence on it; EAX = the object when every step succeeded.
//
//   uint32_t __thiscall ZGEOM_vf108(ZGEOM* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);   // RET 0x1C
//
// engine = [g_pSysInterface + 0x98];
// if ((0x004246B0(engine) & 0xFF) != 0)                                     // __thiscall, no stack args; ONLY AL is tested
//     return this.vf106(a1, a3, a4, a5, a6, 0, a7);                         // call [vtable+0x1A8], 7 stack args (RET 0x1C), EAX = its result
// o = this.vf107(a1, a2, a5, a6, a7);                                       // call [vtable+0x1AC], 5 stack args; o may be NULL (the result is only tested later)
// if (a3 != 0 && a4 != 0) o.vf30(a3, a4);                                   // call [vtable+0x78], 2 stack args; o is dereferenced UNCHECKED here
// ref = 0x00424310([g_pSysInterface + 0x98] /*ECX, re-read*/, o);           // GeomPtrToRef, 1 stack arg; called even with o == NULL
// if (o == 0 || (o->8->0x3C & 0x800000)) return 0;                          // `o->8` dereferenced unchecked
// o.vf82();                                                                 // call [vtable+0x148], no stack args
// if (0x00424330([g] ..., ref) == 0) return 0;                              // GeomRefToPtr, result only tested
// o.vf67(1, 0, 0, 0);                                                       // call [vtable+0x10C], 4 stack args
// if (0x00424330([g] ..., ref) == 0) return 0;
// o.vf67(2, 0, 0, 0);
// if (0x00424320([g] ..., ref) == 0) return 0;                              // GeomRefToBasePtr, result only tested
// 0x005BBFA0(o->8 /*ECX*/, 0x800000, 0);                                    // __thiscall, 2 stack args (RET 8), result ignored
// o.vf83();                                                                 // call [vtable+0x14C], no stack args
// return (0x00424320([g] ..., ref) != 0) ? o : 0;                           // neg eax; sbb eax,eax; and eax,esi: the FULL EAX is o or 0
//
// The global g_pSysInterface is re-read before every one of the 6 calls through it. The ones that matter for EAX: the result of vf106 (path 1) is returned as is. Callee-EAX: every slot-106 / 107 target
// over all classes (0x0043C930, 0x0043FA10, 0x00460460 / 0x0043CA60, 0x0043FC60, 0x004BFEB0) and 0x004246B0 / 0x00424310 / 0x00424320 / 0x00424330 / 0x005BBFA0 write the full EAX on every path
// (tools/audit_callee_eax.py leaky()), so plain calls are exact; vf107's result is kept in ESI, so it is a full register value.
// Verified in the function lab (tests/lab/ZGEOM_vf108.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
const void* engineObj() { return rdp(h2::gp(0x006A8C64), 0x98); }
} // namespace

uint32_t __fastcall ZGEOM_vf108(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7) {
    const uint32_t ok = h2::callThis<uint32_t>(0x004246B0, engineObj());
    if ((ok & 0xFFu) != 0) return h2::vcall<uint32_t>(self, 106, a1, a3, a4, a5, a6, 0u, a7);
    void* const o = h2::vcall<void*>(self, 107, a1, a2, a5, a6, a7);
    if (a3 != 0 && a4 != 0) h2::vcall<uint32_t>(o, 30, a3, a4);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, engineObj(), ptrBits(o));
    if (o == nullptr) return 0u;
    if ((rd<uint32_t>(rdp(o, 8), 0x3C) & 0x800000u) != 0) return 0u;
    h2::vcall<uint32_t>(o, 82);
    if (h2::callThis<uint32_t>(0x00424330, engineObj(), ref) == 0) return 0u;
    h2::vcall<uint32_t>(o, 67, 1u, 0u, 0u, 0u);
    if (h2::callThis<uint32_t>(0x00424330, engineObj(), ref) == 0) return 0u;
    h2::vcall<uint32_t>(o, 67, 2u, 0u, 0u, 0u);
    if (h2::callThis<uint32_t>(0x00424320, engineObj(), ref) == 0) return 0u;
    h2::callThis<uint32_t>(0x005BBFA0, rdp(o, 8), 0x800000u, 0u);
    h2::vcall<uint32_t>(o, 83);
    return h2::callThis<uint32_t>(0x00424320, engineObj(), ref) != 0 ? ptrBits(o) : 0u;
}

} // namespace h2::impl
