// FUN_004cc1f0 -- 0x004CC1F0 -- clothbundle.cpp: look up the list element whose key is `key` (0x004CC1A0, a method of this object) and, when found, ask 0x004CC240 for the geometry object nearest to
// it and call its virtual slot 32 with the two other arguments; returns that object (0 when nothing was found).
//
//   uint32_t __thiscall FUN_004cc1f0(void* this, uint32_t a1, uint32_t a2, uint32_t key);       // RET 0xC; EAX = 0 (nothing found) or the object returned by 0x004CC240
//
//   0x00424330([g_pSysInterface+0x98], key);              // GeomRefToPtr: __thiscall, ONE stack argument (RET 4 through its tail jump), result dead (EAX is overwritten by the next call)
//   r = 0x004CC1A0(this, key);                            // __thiscall, RET 4 (FUN_004cc1a0): the element or 0
//   if (r == 0) return 0;                                 // EAX = r = 0 (`test eax,eax ; jnz`)
//   o = 0x004CC240(this, a2, r);                          // two stack arguments (RET 8); ECX = this is loaded by the caller but the callee overwrites ECX before it reads it (it uses [esp+0x28]),
//                                                         // reproduced with callThis so the receiver is the same; pushes: r first, then a2 (so C order (a2, r))
//   o->vtable[32](a1, a2);                                // slot 32 (+0x80): RET 8 on every class (all 114 vtables of data/vtables_raw.json hold 0x0043D160 -> 0x005BC970 RET 8, ZActor 0x00465400 RET 8)
//   return o;                                             // `mov eax,esi`
// Slot 32 is read from the object that 0x004CC240 returns (a geometry object returned by 0x00424330/0x00428470), whose vtable is the ZGEOM family's: stored-vtable start not visible here.
// EAX AT THE RET: 0 or the 0x004CC240 result in full (`mov eax,esi` after the virtual call), so the virtual call's result is dead: no preload needed.
// Size 80. Verified in the function lab (tests/lab/FUN_004cc1f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004cc1f0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t key) {
    const void* sys = h2::gp(0x006A8C64);
    void* engine = h2::rdp(sys, 0x98);
    h2::callThis<uint32_t>(0x00424330, engine, key);
    const uint32_t r = h2::callThis<uint32_t>(0x004CC1A0, self, key);
    if (r == 0) return 0u;
    void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x004CC240, self, a2, r)));
    h2::vcall<uint32_t>(o, 32, a1, a2);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o));
}

} // namespace h2::impl
