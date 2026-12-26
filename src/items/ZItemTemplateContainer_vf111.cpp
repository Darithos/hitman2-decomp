// ZItemTemplateContainer vtable slot 111 -- 0x00478C00 -- CopyProps: base copy, then (when `other` is a ZItemTemplateContainer, type 0x1007D9) copy every entry of other's list (other+0x7C) into this's list (this+0x7C).
//
//   uint32_t __thiscall ZItemTemplateContainer_vf111(ZItemTemplateContainer* this, ZItemTemplate* other);     // RET 4; EAX = the last call's result (see below)
//
//   0x00472C80(ecx = this, other);                       // ZItemTemplate_vf111 (__thiscall, RET 4), result ignored
//   r = other.vf115(0x001007D9);                         // vtable +0x1CC, 1 stack arg (RET 4); only AL is tested
//   if ((uint8_t)r == 0) return r;                       // EAX = the callee's result as is
//   L = [other+0x7C];  if (L == 0) return r;             // EAX still r
//   L.vf18(&it);                                         // vtable +0x48 (ECX = L, read ONCE here), 1 stack arg (RET 4); it = 12 bytes: the original's frame (`sub esp,0xC`); result ignored
//   r = [other+0x7C].vf20(&it);                          // vtable +0x50, 1 stack arg; [other+0x7C] RE-READ; EAX = the next element (also an argument below)
//   while (it[0] != 0) {                                 // the FIRST DWORD OF THE ITERATOR is tested (`mov ecx,[esp+8]; test ecx,ecx`), not the result
//       [this+0x7C].vf1(r);                              // vtable +0x04, 1 stack arg; [this+0x7C] read here, result ignored (unchecked pointer)
//       r = [other+0x7C].vf20(&it);                      // [other+0x7C] RE-READ
//   }
//   return r;
//
// EAX AT THE RET: the result of the LAST call that writes it: the vf115 result (AL == 0 or no list), or the last vf20 result (a loop exit leaves EAX = that call's result untouched). vf115 (1 target, RET 4)
// and vf20 (2 targets, RET 4) write all of EAX on every path according to the static audit (tools/audit_callee_eax.py `leaky` is False): no preload thunk; the lab mocks always write EAX.
// Locals (R2): `it` is 12 bytes in the original; the slot-18/20 targets may write all of it. The original has no exception frame.
// Verified in the function lab (tests/lab/ZItemTemplateContainer_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplateContainer_vf111(void* self, void* /*edx*/, void* other) {
    uint32_t it[3];                                             // the original's 12-byte iterator
    h2::callThis<uint32_t>(0x00472C80, self, other);
    uint32_t r = h2::vcall<uint32_t>(other, 115, 0x001007D9u);
    if ((r & 0xFFu) == 0u) return r;
    void* const l = h2::rdp(other, 0x7C);
    if (l == nullptr) return r;
    h2::vcall<uint32_t>(l, 18, static_cast<void*>(it));
    r = h2::vcall<uint32_t>(h2::rdp(other, 0x7C), 20, static_cast<void*>(it));
    while (it[0] != 0u) {
        h2::vcall<uint32_t>(h2::rdp(self, 0x7C), 1, r);
        r = h2::vcall<uint32_t>(h2::rdp(other, 0x7C), 20, static_cast<void*>(it));
    }
    return r;
}

} // namespace h2::impl
