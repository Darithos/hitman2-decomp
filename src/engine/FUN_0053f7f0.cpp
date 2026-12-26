// FUN_0053f7f0 -- 0x0053F7F0 -- ingamemap.cpp: shows (vf48(1), +0xC0) the in-game map's geoms: five geoms by id, the map's own list entries, then every
// geom named by a second list. Ids are resolved by 0x00424330 (__thiscall on the engine object [g_pSysInterface+0x98], RET 4: id -> geom or 0).
//
//   uint32_t __thiscall FUN_0053f7f0(void* this);   // plain RET, no stack argument (reads ECX first). No direct caller resolved here.
//
//   for id in this[0x8E], this[0x92]: if (g = 0x00424330(engine, id)) g->vf48(1);
//   g = 0x00424330(engine, this[0x9E]);
//   if (g) { g->vf48(1); 0x005BCC90(g[8], this + 0x2A6) /*thiscall RET 4*/; this[0x6E]->vf48(1); } else 0x005C2BE0(this + 0x2A6) /*thiscall RET 0*/;
//   for id in this[0xA6], this[0xAE]: if (g = 0x00424330(engine, id)) g->vf48(1);
//   list A = this + 0x18E: A->vf18(&itA) (+0x48); for (e = A->vf21(&itA) (+0x54); e; e = A->vf21(&itA))
//       { g = 0x00424330(engine, e[4]); if (g) g->vf48(1); else A->vf17(&itA) (+0x44); }
//   list B = this + 0xBA:  B->vf18(&itB); for (e = B->vf21(&itB); e; e = B->vf21(&itB)) 0x00424330(engine, e[0])->vf48(1);   // unchecked
//
// The engine pointer is re-read from g_pSysInterface (0x006A8C64) before every 0x00424330 call, as the original does. The `test esi,esi` checks of
// `lea esi,[edi+0x18E]` / `lea esi,[edi+0xBA]` (0x0053F8E7 / 0x0053F960) can only be false for a `this` near 0xFFFFFE72: not reproduced (they execute in the
// original, their jumps are never taken). itA / itB are 12-byte iterators in the original's 0x18-byte frame (ESP+8 / ESP+0x14): one 0x18-byte local here.
// EAX AT THE RET: 0 in full (the loop of list B ends only when vf21 returns EAX == 0; `test eax,eax ; jz` / `jnz`).
// Slots are displacements / 4 of the calls (+0xC0 = 48, +0x48 = 18, +0x54 = 21, +0x44 = 17), one stack argument each as the original pushes them.
// Verified in the function lab (tests/lab/FUN_0053f7f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
void* FUN_0053f7f0_Geom(uint32_t id) {
    void* engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<void*>(0x00424330, engine, id);
}
} // namespace

uint32_t __fastcall FUN_0053f7f0(void* self, void* /*edx*/) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    alignas(4) uint8_t frame[0x18];
    void* g = FUN_0053f7f0_Geom(h2::rd<uint32_t>(t, 0x8E));
    if (g) h2::vcall<uint32_t>(g, 48, 1u);
    g = FUN_0053f7f0_Geom(h2::rd<uint32_t>(t, 0x92));
    if (g) h2::vcall<uint32_t>(g, 48, 1u);
    g = FUN_0053f7f0_Geom(h2::rd<uint32_t>(t, 0x9E));
    if (g) {
        h2::vcall<uint32_t>(g, 48, 1u);
        h2::callThis<uint32_t>(0x005BCC90, h2::rdp(g, 8), t + 0x2A6);
        h2::vcall<uint32_t>(h2::rdp(t, 0x6E), 48, 1u);
    } else {
        h2::callThis<uint32_t>(0x005C2BE0, t + 0x2A6);
    }
    g = FUN_0053f7f0_Geom(h2::rd<uint32_t>(t, 0xA6));
    if (g) h2::vcall<uint32_t>(g, 48, 1u);
    g = FUN_0053f7f0_Geom(h2::rd<uint32_t>(t, 0xAE));
    if (g) h2::vcall<uint32_t>(g, 48, 1u);

    void* const listA = t + 0x18E;
    void* const itA = frame;
    h2::vcall<uint32_t>(listA, 18, itA);
    for (void* e = h2::vcall<void*>(listA, 21, itA); e; e = h2::vcall<void*>(listA, 21, itA)) {
        g = FUN_0053f7f0_Geom(h2::rd<uint32_t>(e, 4));
        if (g) h2::vcall<uint32_t>(g, 48, 1u);
        else h2::vcall<uint32_t>(listA, 17, itA);
    }

    void* const listB = t + 0xBA;
    void* const itB = frame + 0xC;
    h2::vcall<uint32_t>(listB, 18, itB);
    uint32_t e = h2::vcall<uint32_t>(listB, 21, itB);
    while (e) {
        g = FUN_0053f7f0_Geom(h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(e)), 0));
        h2::vcall<uint32_t>(g, 48, 1u);
        e = h2::vcall<uint32_t>(listB, 21, itB);
    }
    return e;
}

} // namespace h2::impl
