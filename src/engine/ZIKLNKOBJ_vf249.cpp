// ZIKLNKOBJ vtable slot 249 -- 0x00471E40 -- (re)create the sound/link handle stored at this+0x130 and set up the object it refers to.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf249(ZIKLNKOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 0xC; EAX = this->0x130 (re-read at the end), or 0
//
// frame (0x30 bytes, the original's `sub esp,0x30`): P1 = frame, P2 = frame + 0xC; both are handed to game code, the callee may write the whole region (up to the end of the frame).
// sys = [g_pSysInterface];  if (sys->0x189C == 0) return 0;                                       (EAX = 0)
// if (this->0x130 != 0) {                                                                         (the SAME `sys` register is used for the +0x98 below)
//     o = 0x004242C0(sys->0x98, this->0x130);                                                     (__thiscall-looking, RET 4; the callee ignores ECX: it reads g_pSysInterface itself and tail-jumps vf64)
//     if (o != 0) { 0x00454440(o /*ECX*/);  0x00454420(o);  /* cdecl */ }
//     this->0x130 = 0;
// }
// vt = this->vtable;                                                                              (read ONCE, used for the next two calls)
// r388 = vt[0x388](this);                                                                         (slot 226: NO stack argument, plain RET)
// vt[0x36C](this, r388, P2, P1);                                                                  (slot 219: RET 0xC; the original pushes P1, P2 BEFORE the 0x388 call, which does not pop them)
// r424 = 0x00424310([g_pSysInterface]->0x98, this);                                               (GeomPtrToRef, RET 4; the global is re-read)
// v9 = this->vf9(...);                                                                            (slot 0x24, the vtable is RE-READ here; plain RET, takes no arguments)
// r = 0x00441320(v9 /*ECX*/, P2, P1, a1, a2, r424, 0);                                            (RET 0x18: the pushes made for it start before the 0x424310 call: the `0` first)
// this->0x130 = r;
// e = 0x004242C0([g_pSysInterface]->0x98, r);                                                     (global re-read)
// if (e != 0) {
//     old = e->0x5C;  e->0x5C = a3;  e->0x28 = 2;  e->0x58 = a3 - old;
//     if (AL([[g_pSysInterface]->0x189C]->vf28(e->0x70)) != 0) { e->0x7C = 0x42A00000; e->0x50 = 0x43160000; e->0x54 = 0x46700000; }       (global and field re-read)
// }
// return this->0x130;                                                                             (re-read)
//
// EAX AUDIT: this-receiver slots 9 / 219 / 226 are inside the ZIKLNKOBJ hierarchy (0x0043EDE0, 0x004706C0, 0x004704C0) and not leaky; 0x00441320 and 0x004242C0 / 0x00424310 are not leaky
//   (they write EAX on every path), the stored / passed results are the callees' full EAX. The result of slot 28 is only tested in AL. The early exit returns EAX = 0 in full (`xor eax,eax`).
// R2: P1 / P2 point into a 0x30-byte local like the original's frame (P2 + 0x24 == end of frame).
// Globals: 0x006A8C64 (g_pSysInterface, pointer): read at the entry (+0x189C null-tested, +0x98 used from the SAME read), then once more before 0x00424310, before the second 0x004242C0
//   (+0x98) and for the slot-28 lookup (+0x189C, unchecked): 4 reads in this order.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf249.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf249(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    alignas(4) uint8_t frame[0x30];
    uint8_t* const p1 = frame;
    uint8_t* const p2 = frame + 0xC;
    const void* const sys = h2::gp(0x006A8C64);
    if (h2::rdp(sys, 0x189C) == nullptr) return 0u;
    const uint32_t h = rd<uint32_t>(self, 0x130);
    if (h != 0u) {
        const void* const helper = h2::rdp(sys, 0x98);
        const uint32_t o = h2::callThis<uint32_t>(0x004242C0, helper, h);
        if (o != 0u) {
            const void* const op = reinterpret_cast<const void*>(static_cast<uintptr_t>(o));
            h2::callThis<uint32_t>(0x00454440, op);
            h2::callCdecl<uint32_t>(0x00454420, o);
        }
        wr<uint32_t>(self, 0x130, 0u);
    }
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(self, 0)));
    const uint32_t r388 = reinterpret_cast<uint32_t(__thiscall*)(const void*)>(vt[226])(self);
    reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, void*, void*)>(vt[219])(self, r388, static_cast<void*>(p2), static_cast<void*>(p1));
    const uint32_t r424 = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), static_cast<const void*>(self));
    const uint32_t v9 = h2::vcall<uint32_t>(self, 9);
    const uint32_t r = h2::callThis<uint32_t>(0x00441320, reinterpret_cast<const void*>(static_cast<uintptr_t>(v9)), static_cast<void*>(p2), static_cast<void*>(p1), a1, a2, r424, 0u);
    wr<uint32_t>(self, 0x130, r);
    const uint32_t e = h2::callThis<uint32_t>(0x004242C0, h2::rdp(h2::gp(0x006A8C64), 0x98), r);
    if (e != 0u) {
        void* const ep = reinterpret_cast<void*>(static_cast<uintptr_t>(e));
        const uint32_t old = rd<uint32_t>(ep, 0x5C);
        wr<uint32_t>(ep, 0x5C, a3);
        wr<uint32_t>(ep, 0x28, 2u);
        wr<uint32_t>(ep, 0x58, a3 - old);
        const uint32_t arg = rd<uint32_t>(ep, 0x70);
        const void* const sl = h2::rdp(h2::gp(0x006A8C64), 0x189C);
        const uint32_t al = h2::vcall<uint32_t>(sl, 28, arg);
        if ((al & 0xFFu) != 0u) {
            wr<uint32_t>(ep, 0x7C, 0x42A00000u);
            wr<uint32_t>(ep, 0x50, 0x43160000u);
            wr<uint32_t>(ep, 0x54, 0x46700000u);
        }
    }
    return rd<uint32_t>(self, 0x130);
}

} // namespace h2::impl
