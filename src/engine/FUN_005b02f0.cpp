// FUN_005b02f0 -- 0x005B02F0 -- vtable slot 38 (0x0065F258, data reference only) of the class with vtable 0x0065F1C0: masked-table compare.
//
//   uint32_t __thiscall FUN_005b02f0(void* this, uint32_t x);       // RET 4
//
//   mask = [this+0x10] ; tab = [this+4] ;                            // `mov edx,[ecx+0x10] ; mov ecx,[ecx+4]`
//   k    = ~mask & x ;                                               // `not eax ; and eax,esi` (the last write of EAX before the compare)
//   v    = tab[mask & x] & ~mask ;                                   // `and edx,esi ; mov edx,[ecx+edx*4] ; and edx,eax(~mask)`
//   return (k & 0xFFFFFF00) | (v == k) ;                             // `cmp edx,eax ; setz al`: ONLY AL is written, so EAX bits 8..31 = those of k = ~mask & x
//
// EAX is always fully written before the SETZ (`mov eax,edx`, `not eax`, `and eax,esi`), so no entryEax; the upper 24 bits are k's. Verified in the function lab (tests/lab/FUN_005b02f0.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b02f0(void* self, void* /*edx*/, uint32_t x) {
    const uint32_t mask = h2::rd<uint32_t>(self, 0x10);
    const void* const tab = h2::rdp(self, 4);
    const uint32_t v = h2::rd<uint32_t>(tab, static_cast<uintptr_t>(mask & x) * 4u) & ~mask;
    const uint32_t k = ~mask & x;
    return (k & 0xFFFFFF00u) | (v == k ? 1u : 0u);
}

} // namespace h2::impl
