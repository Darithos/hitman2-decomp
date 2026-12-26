// ZItem vtable slot 176 -- 0x004741B0 -- "set the linked geometry reference at this+0x60": validate the new reference, notify the objects held in the list at this+0x6C, store it, call vf171.
//
//   uint32_t __thiscall ZItem_vf176(ZItem* this, uint32_t ref);       // RET 4; EAX = the OLD value of this+0x60 (read first, kept in EBX)
//
//   old = [this+0x60];  edi = ref;
//   if (edi) { o = 0x00424330(engine, edi);                                   // engine = [g_pSysInterface 0x006A8C64] + 0x98, re-read for every call; __thiscall, 1 arg (GeomRefToPtr)
//              if (!o || !(AL of o->vf115(0x1007D3))) edi = 0; }              // vtable slot 115 (0x1CC), 1 arg; ONLY AL is tested (the callee 0x0043E880 writes only AL)
//   if (!0x00424330(engine, edi)) {                                           // unresolved reference: build and destroy a throw-away ZString
//        r = this->vf113(&zs, 1);                                             // vtable slot 113 (0x1C4), args (&zs, 1) = 0x0043C550 (RET 8, ends in MOV EAX,ESI: full EAX), zs = 0x80-byte local
//        0x005B3060(r);                                                       // thiscall, no args, result unused (it is `mov eax,[ecx]; ret`)
//        0x005B28D0(&zs); }                                                   // ZString destructor, result unused
//   if (lst = [this+0x6C]) {                                                  // a 0x005ADE50 list (vtable 0x0063B530)
//        lst->vf18(&it);                                                      // slot 18 (0x48), 1 arg: initialise the 12-byte iterator `it` (the original has 12 bytes of room: [it], [it+4], [it+8])
//        x = [this+0x6C]->vf20(&it);                                          // slot 20 (0x50), 1 arg; EAX = next element or 0 (0x005AE2D0 writes the full EAX on every path)
//        while (it[0]) { o = 0x00424330(engine, x);  if (o) o->vf127(1);      // x = THE FULL EAX of the last slot-20 call (pushed by the original); slot 127 (0x1FC), 1 arg, result unused
//                        x = [this+0x6C]->vf20(&it); } }                      // [this+0x6C] is re-read before every slot-20 call
//   [this+0x6C]->vf3();                                                       // slot 3 (0x0C), no args; the original does NOT null-check the list here (a null list crashes it as well)
//   [this+0x60] = edi;  this->vf171(0, 0);                                    // slot 171 (0x2AC), 2 args (RET 8); the store happens between the vtable read and the call
//   return old;
// Callee-EAX: the only results that reach anything are: 0x00424330 (tested/used as an object: 0x00428470 writes the full EAX on both paths), slot 115 (AL only, tested as AL),
// slot 113 (single target 0x0043C550, full EAX), slot 20 (single target 0x005AE2D0 for both list vtables, full EAX). The function's own EAX is `old` (EBX), a plain load.
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read 3 times in the straight line + once per list element, used unchecked).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZItem_vf176.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline const void* P(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
inline const void* engine() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
inline uint32_t geomToPtr(uint32_t ref) { return h2::callThis<uint32_t>(0x00424330, engine(), ref); }
} // namespace

uint32_t __fastcall ZItem_vf176(void* self, void* /*edx*/, uint32_t ref) {
    uint8_t zs[0x80];                                          // ZString local: the original's frame has 0x80 bytes of room for it
    uint32_t it[3];                                            // list iterator: 12 bytes of room
    const uint32_t old = h2::rd<uint32_t>(self, 0x60);
    uint32_t edi = ref;
    if (edi != 0u) {
        const uint32_t o = geomToPtr(edi);
        bool keep = false;
        if (o != 0u) keep = static_cast<uint8_t>(h2::vcall<uint32_t>(P(o), 115, 0x1007D3u)) != 0u;
        if (!keep) edi = 0u;
    }
    if (geomToPtr(edi) == 0u) {
        const uint32_t r = h2::vcall<uint32_t>(self, 113, static_cast<const void*>(zs), 1u);
        h2::callThis<uint32_t>(0x005B3060, P(r));
        h2::callThis<uint32_t>(0x005B28D0, static_cast<const void*>(zs));
    }
    const void* const lst = h2::rdp(self, 0x6C);
    if (lst != nullptr) {
        h2::vcall<uint32_t>(lst, 18, static_cast<const void*>(it));
        uint32_t x = h2::vcall<uint32_t>(h2::rdp(self, 0x6C), 20, static_cast<const void*>(it));
        while (it[0] != 0u) {
            const uint32_t o = geomToPtr(x);
            if (o != 0u) h2::vcall<uint32_t>(P(o), 127, 1u);
            x = h2::vcall<uint32_t>(h2::rdp(self, 0x6C), 20, static_cast<const void*>(it));
        }
    }
    h2::vcall<uint32_t>(h2::rdp(self, 0x6C), 3);
    h2::wr<uint32_t>(self, 0x60, edi);
    h2::vcall<uint32_t>(self, 171, 0u, 0u);
    return old;
}

} // namespace h2::impl
