// ZBaseGeom::IsDerivedFrom -- 0x005BDB40 -- does the class chain of this geom's type record contain the given type id?
//
//   uint32_t __thiscall ZBaseGeom::IsDerivedFrom(ZBaseGeom* this, uint32_t typeId);   // RET 4; AL = 0/1, the UPPER 24 BITS OF EAX ARE LEFT OVER (see below)
//
//   rec = this[0x54]                                   // the type record (a pointer)
//   if (rec == null) return typeId == 0x200002;        // EAX = 0 (the null just tested) | setz al: exactly 0 or 1
//   for (n = rec[0x0C]; n != null; n = n[0x0C])        // a linked list of class nodes
//       if (n[0x23] == typeId) return (n & ~0xFF) | 1; // `mov al,1`: EAX = the NODE POINTER with its low byte replaced by 1 (not a clean 0/1: callers test AL)
//   return 0;                                          // `xor al,al` with EAX = 0 (the null that ended the loop)
//
// n[0x23] is an unaligned dword. A non-null rec with a null rec[0x0C] is handled as the original does: the loop is skipped (rec[0x0C] is tested before it is used).
// Callers: `push typeId; mov ecx,geom; call; test al,al` (0x004BA6A0 ...). Verified in the function lab (tests/lab/ZBaseGeom_IsDerivedFrom.cpp): full EAX compared.
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZBaseGeom_IsDerivedFrom(void* self, void* /*edx*/, uint32_t typeId) {
    const void* rec = h2::rdp(self, 0x54);
    if (!rec) return typeId == 0x00200002u ? 1u : 0u;
    for (const void* n = h2::rdp(rec, 0x0C); n; n = h2::rdp(n, 0x0C)) {
        if (h2::rd<uint32_t>(n, 0x23) == typeId) return (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(n)) & 0xFFFFFF00u) | 1u;
    }
    return 0u;
}

} // namespace h2::impl
