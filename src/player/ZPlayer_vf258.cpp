// ZPlayer vtable slot 258 -- 0x0045E2F0 -- resolve a geometry reference through the engine object, pass two of this's name buffers to the geometry's helper object, and remember the
// reference at this+0x1FD unless this->vf259() already returns it.
//
//   uint32_t __thiscall ZPlayer_vf258(ZPlayer* this, uint32_t ref);      // RET 4; EAX: 0 when the reference does not resolve, else the full EAX result of this->vf259()
//
// engine = [[0x006A8C64] + 0x98];                                       // g_pSysInterface (pointer global, unchecked)
// geom = 0x00424330(engine, ref);                                       // GeomRefToPtr (__thiscall, RET 4: `mov ecx,[ecx+4]; jmp 0x428470`), EAX = pointer or 0 (a full write: 0x428470 `test eax,eax`
//                                                                       //   / `mov eax,[eax+0x54]`; audit: non-leaky)
// if (geom == 0) { this->+0x1FD = 0; return 0; }                        // EAX = 0 here (the callee's result, tested zero)
// helper = 0x005BF250([geom+8] /*ECX*/);                                // __thiscall, RET 0
// if (helper) 0x005BD0E0(helper /*ECX*/, this+0xA39, this+0xA5D);       // __thiscall, RET 8, result ignored
// r = this->vf259();                                                    // [this]+0x40C, __thiscall, RET 0: the same class hierarchy only (ZHITMAN2/ZPlayer: 0x0046F860, non-leaky)
// if (r != ref) this->+0x1FD = ref;                                     // unaligned dword store
// return r;                                                             // EAX of the last virtual call (cmp does not write EAX)
// Callee-EAX: vf259 (slot 0x40C) is called through `this`, so its targets are the ZPlayer/ZHITMAN2 methods only; tools/audit_callee_eax.py finds no leaky path in them, so the plain
// virtual call returns the original's full EAX. Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZPlayer_vf258.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZPlayer_vf258(void* self, void* /*edx*/, uint32_t ref) {
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const geom = h2::callThis<void*>(0x00424330, engine, ref);
    if (geom == nullptr) {
        h2::wr<uint32_t>(self, 0x1FD, 0u);
        return 0u;
    }
    void* const helper = h2::callThis<void*>(0x005BF250, h2::rdp(geom, 0x08));
    if (helper != nullptr) {
        h2::callThis<uint32_t>(0x005BD0E0, helper, static_cast<void*>(static_cast<uint8_t*>(self) + 0xA39), static_cast<void*>(static_cast<uint8_t*>(self) + 0xA5D));
    }
    const uint32_t r = h2::vcall<uint32_t>(self, 0x40C / 4);
    if (r != ref) h2::wr<uint32_t>(self, 0x1FD, ref);
    return r;
}

} // namespace h2::impl
