// ZBaseGeom::RemoveDynamicParent -- 0x005BB500 -- clear the "has dynamic parent" flag and, when the parent's class has bit 0x100000, recurse into the parent's children.
//
//   uint32_t __thiscall ZBaseGeom::RemoveDynamicParent(ZBaseGeom* this);   // plain RET, no stack argument; EAX = the value the last step left (see below)
//
//   this[0x3C] &= 0xBFFFFFFF;  *(uint16_t*)(this+0x5C) = 0;
//   p = this[0x54];                                        // the parent record (may be null)
//   flags = p ? p[0x0C][0x23] : 0x00200002;                // unaligned dword of the record's class node (p[0x0C] is dereferenced unchecked); bit 0x100000 is not set in the default
//   if (flags & 0x100000)                                  // (p is non-null here)
//       for (c = p[0x50]; c != null; c = c[0x60])          // c[0x60] is re-read AFTER the call (the callee may change it)
//           flags = RemoveDynamicParent(c);                // recursive direct call, thiscall, no stack argument
//   return flags;                                          // EAX: `flags` or the last recursive call's result
//
// EAX at the ret: the callee-EAX rule. The recursive callee (the function itself) writes ALL of EAX on every path (`mov eax,[..+0x23]` / `mov eax,0x200002` precede its only ret), so the
// pass-through is a plain call here (no preload thunk). The recursion goes through h2::callThis so the lab can mock it (in the game it reaches the hooked entry = this function).
// Not drivable in the lab: a non-null p whose p[0x0C] is null (the original dereferences null+0x23: page 0 cannot be mapped).
// Verified in the function lab (tests/lab/ZBaseGeom_RemoveDynamicParent.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBaseGeom_RemoveDynamicParent(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x3C, h2::rd<uint32_t>(self, 0x3C) & 0xBFFFFFFFu);
    h2::wr<uint16_t>(self, 0x5C, 0);
    const void* p = h2::rdp(self, 0x54);
    uint32_t eax = p ? h2::rd<uint32_t>(h2::rdp(p, 0x0C), 0x23) : 0x00200002u;
    if (eax & 0x00100000u) {
        for (void* c = h2::rdp(p, 0x50); c; c = h2::rdp(c, 0x60))
            eax = h2::callThis<uint32_t>(0x005BB500, c);
    }
    return eax;
}

} // namespace h2::impl
