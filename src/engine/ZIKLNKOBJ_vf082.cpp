// ZIKLNKOBJ vtable slot 82 -- 0x00471700 -- (re)initialise the link object: walk the child list of vf9(), refresh the cached strings and register with the engine objects.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf082(ZIKLNKOBJ* this);            // plain RET; EAX = the result of this->vf221(...) in full (callers may read it)
//
// frame (16 bytes, the original's `sub esp,0x10`):  frame[0] = list cursor, frame[1..3] = a 12-byte vector (read back at frame[2], its Y).
// cur = vf9()->0x8;  frame[0] = cur;  while (cur != 0) { 0x005BBFA0(cur /*ECX*/, 0, 0x2001D); frame[0] = ...vf9()->vf21(&frame[0]); cur = frame[0]; }     (vf9 = slot 0x24 is re-called each turn)
// 0x0047C7D0(this);                                          (__thiscall, no stack arguments)
// e = [g_pSysInterface]->0x189C;  if (e != 0) {                                        (the global is read here, then AGAIN for each of the next two lookups)
//     this->0x120 = e->vf23(0x686B34 /*string*/);  e2 = [g_pSysInterface]->0x189C (re-read, not tested);  this->0x128 = e2->vf23(0x686B2C);  this->0x124 = this->0x120;
// }
// o = [[g_pSysInterface]->0x98]->0xAD8;  p = o->vf144(0x6864E0, 0);  p->vf128(this);  this->vf205();
// vt = this->vtable;                                         (read ONCE: the two calls below use the same table)
// r388 = vt[0x388](this);                                    (slot 226: no stack argument, plain RET; the pointer pushed before it stays on the stack for the next call)
// r = vt[0x374](this, r388, &frame[1]);                      (slot 221: RET 8)
// this->0x1ED (unaligned float) = (float)(frame[2] + [0x006489E8]);   fld dword [frame+8] ; fadd dword [0x6489E8] ; fstp dword [this+0x1ED]    (x87, `__asm`)
// return r;
//
// EAX AUDIT: this-receiver slots 9, 205, 221, 226 resolve inside the ZIKLNKOBJ / ZCTRLIKLNKOBJ hierarchy to 0x0043EDE0, 0x00471690, 0x00470710, 0x004704C0 and none of them
//   can return without writing all of EAX (tools/audit_callee_eax.py logic: not leaky), so the plain results are the original's. Slot 23 (every class: 2 targets) is not leaky either (its
//   result is stored). The results of slots 21/128/144 and of 0x005BBFA0 / 0x0047C7D0 are not returned or stored (144's result is used as a pointer). Slot 226 (R388) is pushed as 374's argument.
// R2: only `&frame[0]` and `&frame[1]` are handed to game code; the original's frame is the same 16 bytes (S0-0x10 .. S0), the callees write at most 12 bytes at +4 / 4 bytes at +0.
// Global read: 0x006A8C64 (g_pSysInterface, pointer, THREE times in this order, +0x189C null-tested only the first time). 0x006489E8 is a .rdata float constant.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf082(void* self, void* /*edx*/) {
    uint32_t frame[4];
    const void* const a = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 9)));
    frame[0] = rd<uint32_t>(a, 8);
    while (frame[0] != 0u) {
        h2::callThis<uint32_t>(0x005BBFA0, reinterpret_cast<const void*>(static_cast<uintptr_t>(frame[0])), 0u, 0x0002001Du);
        const void* const b = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 9)));
        h2::vcall<uint32_t>(b, 21, static_cast<void*>(&frame[0]));
    }
    h2::callThis<uint32_t>(0x0047C7D0, self);
    {
        const void* const e = h2::rdp(h2::gp(0x006A8C64), 0x189C);
        if (e != nullptr) {
            wr<uint32_t>(self, 0x120, h2::vcall<uint32_t>(e, 23, 0x00686B34u));
            const void* const e2 = h2::rdp(h2::gp(0x006A8C64), 0x189C);
            wr<uint32_t>(self, 0x128, h2::vcall<uint32_t>(e2, 23, 0x00686B2Cu));
            wr<uint32_t>(self, 0x124, rd<uint32_t>(self, 0x120));
        }
    }
    {
        const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const void* const f = h2::rdp(eng, 0xAD8);
        const void* const o = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(f, 144, 0x006864E0u, 0u)));
        h2::vcall<uint32_t>(o, 128, self);
    }
    h2::vcall<uint32_t>(self, 205);
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(self, 0)));
    const uint32_t r388 = reinterpret_cast<uint32_t(__thiscall*)(const void*)>(vt[226])(self);
    const uint32_t r = reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, void*)>(vt[221])(self, r388, static_cast<void*>(&frame[1]));
    {
        const uint32_t kAddr = 0x006489E8u;                 // .rdata float constant
        const float* const y = reinterpret_cast<const float*>(&frame[2]);
        uint8_t* const dst = static_cast<uint8_t*>(self) + 0x1ED;
        __asm {
            mov  eax, y
            fld  dword ptr [eax]
            mov  ecx, kAddr
            fadd dword ptr [ecx]
            mov  edx, dst
            fstp dword ptr [edx]
        }
    }
    return r;
}

} // namespace h2::impl
