// ZItem vtable slot 186 -- 0x004744D0 -- find the entry of the list at this+0x70 whose geometry name equals `name`; move that entry over to the lists at +0x6C / +0x74 and return its geometry object.
//
//   uint32_t __thiscall ZItem_vf186(ZItem* this, const char* name);            // RET 4; EAX = the geometry object found, or 0
//
// frame: a 12-byte iterator `it` (the original's [S0-0xC, S0), handed to the list as &it)
// l = this->0x70;  if (l == 0) return 0;
// l->vf18(&it);  e = this->0x70->vf21(&it);  if (e == 0) return 0;                          (slot 0x48 / 0x54, one argument)
// loop {
//     g = 0x00424330([g_pSysInterface]->0x98, *(uint32_t*)e);                               (the global is read once per turn, AFTER the entry's first dword; GeomRefToPtr, __thiscall, RET 4)
//     if (g == 0) this->0x70->vf17(&it);                                                    (slot 0x44)
//     else {
//         s = g->0x4;  if (s == 0) s = 0x00684A94;                                          (a .rdata string)
//         if (0x00619070(s, name) == 0) {                                                   (__cdecl, 2 arguments; the original pops them with `add esp,8`; EAX tested in full)
//             this->0x6C->vf16(*(uint32_t*)e);  this->0x74->vf16(*(uint32_t*)e);            (slot 0x40, one argument)
//             this->0x70->vf17(&it);
//             return g;                                                                     (EAX = ebx = the 0x00424330 result)
//         }
//     }
//     e = this->0x70->vf21(&it);  if (e == 0) return 0;                                     (`xor eax,eax` at the exit)
// }
// EAX AUDIT: the only results that reach EAX are `xor eax,eax` (0) and EBX = the 0x00424330 result, which writes the full EAX on every path (0x00424310/0x00424330 -> 0x00428470); slot 21 (all 3
//   targets) is not leaky and its result is a pointer or 0; 0x00619070 writes EAX (its result is only tested: both zero and non-zero are driven in the lab).
// R2: only `&it` is handed to the game, a 12-byte local like the original's iterator room.
// Global read: 0x006A8C64 (g_pSysInterface, pointer, once per list entry, unchecked).
// Verified in the function lab (tests/lab/ZItem_vf186.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

uint32_t __fastcall ZItem_vf186(void* self, void* /*edx*/, uint32_t name) {
    uint8_t it[12];
    if (rdp(self, 0x70) == nullptr) return 0u;
    h2::vcall<uint32_t>(rdp(self, 0x70), 18, static_cast<void*>(it));
    uint32_t e = h2::vcall<uint32_t>(rdp(self, 0x70), 21, static_cast<void*>(it));
    if (e == 0u) return 0u;
    for (;;) {
        const void* const ep = reinterpret_cast<const void*>(static_cast<uintptr_t>(e));
        const uint32_t ref = rd<uint32_t>(ep, 0);
        const uint32_t g = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
        if (g == 0u) {
            h2::vcall<uint32_t>(rdp(self, 0x70), 17, static_cast<void*>(it));
        } else {
            uint32_t s = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(g)), 4);
            if (s == 0u) s = 0x00684A94u;
            if (h2::callCdecl<uint32_t>(0x00619070, s, name) == 0u) {
                h2::vcall<uint32_t>(rdp(self, 0x6C), 16, rd<uint32_t>(ep, 0));
                h2::vcall<uint32_t>(rdp(self, 0x74), 16, rd<uint32_t>(ep, 0));
                h2::vcall<uint32_t>(rdp(self, 0x70), 17, static_cast<void*>(it));
                return g;
            }
        }
        e = h2::vcall<uint32_t>(rdp(self, 0x70), 21, static_cast<void*>(it));
        if (e == 0u) return 0u;
    }
}

} // namespace h2::impl
