// ZItemTemplateWeapon vtable slot 111 -- 0x00475360 -- CopyProps: base copy, then (when `other` is a ZItemTemplateWeapon, type 0x1007D4) copy the weapon property block of other into this and every entry
// of other's list (other+0xBC) into this's list (this+0xBC).
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf111(ZItemTemplateWeapon* this, ZItemTemplate* other);     // RET 4; EAX = see below
//
//   0x0043F960(ecx = this, other);                       // ZGROUP_vf111 (__thiscall, RET 4; ends in a tail jmp to the ZGEOM_vf111 thunk), result ignored
//   r = other.vf115(0x001007D4);                         // vtable +0x1CC, 1 stack arg (RET 4); only AL is tested
//   if ((uint8_t)r == 0) return r;                       // EAX = the callee's result as is
//   byte  [this+0xE2] = [other+0xE2];   dword [this+0xC0] = [other+0xC0];   dword [this+0xDC] = [other+0xDC];   dword [this+0xB4] = [other+0xB4];   dword [this+0xB8] = [other+0xB8];
//   dword [this+0xC4] = [other+0xC4];   [0xC8]; [0xCC];   [0xD0] (kept in EAX);   [0xD4];   [0xD8];   byte [0xE1] (kept in AL);   byte [0xE0];   dword (unaligned) [this+0xEF] = [other+0xEF];
//       (the loads and stores are done pair by pair in this order: with other == this nothing changes)
//   L = [other+0xBC];  if (L == 0) return (EAX = ([other+0xD0] & 0xFFFFFF00) | byte [other+0xE1]);       // see below
//   L.vf18(&it);                                         // vtable +0x48 (ECX = L, read ONCE here), 1 stack arg (RET 4); it = 12 bytes: the original's frame (`sub esp,0xC`); result ignored
//   r = [other+0xBC].vf20(&it);                          // vtable +0x50, 1 stack arg; [other+0xBC] RE-READ; EAX = the next element (also an argument below)
//   while (it[0] != 0) {                                 // the FIRST DWORD OF THE ITERATOR is tested (`mov ecx,[esp+8]; test ecx,ecx`), not the result
//       [this+0xBC].vf1(r);                              // vtable +0x04, 1 stack arg; [this+0xBC] read here, result ignored (unchecked pointer)
//       r = [other+0xBC].vf20(&it);                      // [other+0xBC] RE-READ
//   }
//   return r;
//
// EAX AT THE RET: AL == 0 path: the vf115 result; no-list path (`test ecx,ecx; jz`): the copy sequence leaves EAX = the dword [other+0xD0] (loaded 4753e8) with its low byte replaced by the byte
// [other+0xE1] (`mov al,[esi+0xe1]` at 47540c; nothing writes EAX after that) -- computed from the values the code READ; list paths: the result of the last vf20 call. vf115 (1 target) and vf20
// (2 targets) write all of EAX on every path per the static audit (tools/audit_callee_eax.py `leaky` False), so no preload thunk.
// Locals (R2): `it` is 12 bytes in the original; the slot-18/20 targets may write all of it. The original has no exception frame.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf111.cpp), incl. other == this. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplateWeapon_vf111(void* self, void* /*edx*/, void* other) {
    uint32_t it[3];                                             // the original's 12-byte iterator
    h2::callThis<uint32_t>(0x0043F960, self, other);
    uint32_t r = h2::vcall<uint32_t>(other, 115, 0x001007D4u);
    if ((r & 0xFFu) == 0u) return r;
    wr<uint8_t>(self, 0xE2, rd<uint8_t>(other, 0xE2));
    wr<uint32_t>(self, 0xC0, rd<uint32_t>(other, 0xC0));
    wr<uint32_t>(self, 0xDC, rd<uint32_t>(other, 0xDC));
    wr<uint32_t>(self, 0xB4, rd<uint32_t>(other, 0xB4));
    wr<uint32_t>(self, 0xB8, rd<uint32_t>(other, 0xB8));
    wr<uint32_t>(self, 0xC4, rd<uint32_t>(other, 0xC4));
    wr<uint32_t>(self, 0xC8, rd<uint32_t>(other, 0xC8));
    wr<uint32_t>(self, 0xCC, rd<uint32_t>(other, 0xCC));
    const uint32_t d0 = rd<uint32_t>(other, 0xD0);
    wr<uint32_t>(self, 0xD0, d0);
    wr<uint32_t>(self, 0xD4, rd<uint32_t>(other, 0xD4));
    wr<uint32_t>(self, 0xD8, rd<uint32_t>(other, 0xD8));
    const uint8_t e1 = rd<uint8_t>(other, 0xE1);
    wr<uint8_t>(self, 0xE1, e1);
    wr<uint8_t>(self, 0xE0, rd<uint8_t>(other, 0xE0));
    wr<uint32_t>(self, 0xEF, rd<uint32_t>(other, 0xEF));
    void* const l = rdp(other, 0xBC);
    if (l == nullptr) return (d0 & 0xFFFFFF00u) | e1;
    h2::vcall<uint32_t>(l, 18, static_cast<void*>(it));
    r = h2::vcall<uint32_t>(rdp(other, 0xBC), 20, static_cast<void*>(it));
    while (it[0] != 0u) {
        h2::vcall<uint32_t>(rdp(self, 0xBC), 1, r);
        r = h2::vcall<uint32_t>(rdp(other, 0xBC), 20, static_cast<void*>(it));
    }
    return r;
}

} // namespace h2::impl
