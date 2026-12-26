// ZBaseGeom::LightNotifyPotentialDetachment -- 0x005BF750 -- zbasegeom.cpp: bumps (a1 != 0) / drops (a1 == 0) the light-attachment counter [obj+0x58] of every object in the list the engine's manager hands out for [this+0x6C], once per state change of this object's own
// flag byte [this+0x58] (set to 1 / cleared).
//   f = byte [this+0x58];   if (a1 low byte != 0) { if (f) return;   m = manager;   if (m) { arr = m->vf2(&count, [this+0x6C]) (+8, 2 args);  for (i < count) { ++byte [arr[i]+0x58];  [arr[i]+0x3C] |= 0x01000000 } }   [this+0x58] = 1 }
//   else                         { if (!f) return;   m = manager;   if (m) { arr = m->vf2(&count, [this+0x6C]);  for (i < count) if (byte [arr[i]+0x58] != 0) --byte [arr[i]+0x58] }   [this+0x58] = 0 }
//   manager m = [[ *[0x006643D8] ]+0x98]+0x5D1F] (g_pSysInterface 0x006A8C64 -> +0x98 engine -> the unaligned dword +0x5D1F; may be null)
//
//   uint32_t __thiscall ZBaseGeom_LightNotifyPotentialDetachment(void* this, uint8_t a1);   // RET 4;  a1 is tested through its low byte (`mov al,[esp+4]`)
//   EAX AT THE RET: the early exits return the caller's EAX (entryEax) with AL = [this+0x58]; the other paths the vf2 result (the array pointer) or, when the manager is null, the value of the .rdata cell [0x006643D8] (0x006A8C64):
//   `entryEax` is the second parameter (the hook stub's convention: the caller's EAX arrives in EDX).
//   Globals: g_pSysInterface 0x006A8C64 via the .rdata dword 0x006643D8. receiver unknown slot 2 (the light / geometry manager). Plain C++; the virtual call's EDX is not modelled (the original passes EDX = &count).
// Verified in the function lab (tests/lab/ZBaseGeom_LightNotifyPotentialDetachment.cpp; EaxThunk for the original). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBaseGeom_LightNotifyPotentialDetachment(void* self, uint32_t entryEax, uint32_t a1) {
    const uint8_t f = h2::rd<uint8_t>(self, 0x58);
    uint32_t eax = (entryEax & ~0xFFu) | f;                                  // mov al,[esp+4] ; mov al,[this+0x58]
    const bool attach = (a1 & 0xFFu) != 0;
    if (attach ? (f != 0) : (f == 0)) return eax;
    const uint32_t cell = h2::g<uint32_t>(0x006643D8);
    eax = cell;
    void* const sys = h2::rdp(reinterpret_cast<void*>(static_cast<uintptr_t>(cell)), 0);
    void* const eng = h2::rdp(sys, 0x98);
    void* const m = h2::rdp(eng, 0x5D1F);
    if (m != nullptr) {
        uint32_t count = 0;
        eax = h2::vcall<uint32_t>(m, 2, &count, h2::rd<uint32_t>(self, 0x6C));
        void* const arr = reinterpret_cast<void*>(static_cast<uintptr_t>(eax));
        for (uint32_t i = 0; i < count; ++i) {
            void* const o = h2::rdp(arr, 4u * i);
            if (attach) {
                h2::wr<uint8_t>(o, 0x58, static_cast<uint8_t>(h2::rd<uint8_t>(o, 0x58) + 1));
                h2::wr<uint32_t>(o, 0x3C, h2::rd<uint32_t>(o, 0x3C) | 0x01000000u);
            } else {
                const uint8_t cl = h2::rd<uint8_t>(o, 0x58);
                if (cl != 0) h2::wr<uint8_t>(o, 0x58, static_cast<uint8_t>(cl - 1));
            }
        }
    }
    h2::wr<uint8_t>(self, 0x58, attach ? 1 : 0);
    return eax;
}

} // namespace h2::impl
