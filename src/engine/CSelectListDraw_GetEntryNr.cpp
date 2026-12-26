// CSelectListDraw_GetEntryNr -- 0x0055C480 -- address of entry `idx` of the list (0x48 bytes each, starting at this+0x9A), or 0 when idx >= the entry count [this+0x96]. Referenced only from a
// vtable slot (0x0065CED8 = slot 50 of the vtable 0x0065CE10 that the constructor stores into [this]; Close / GetSelected call this slot with [this+0x26AA]).
//
//   uint32_t __thiscall CSelectListDraw_GetEntryNr(void* this, uint32_t idx);   // RET 4; EAX = 0 or a pointer, full EAX on every path
//
//   if ([this+0x96] <= idx) return 0;                         // `cmp [ecx+0x96],eax ; jbe` : UNSIGNED compare (count <= idx)
//   return this + idx*9*8 + 0x9A;                             // `lea eax,[eax+eax*8]` ; `lea eax,[ecx+eax*8+0x9a]` (32-bit arithmetic)
//
// PS2 twin: the same test (`param_1 < count`) and the same address at the PS2 offsets.
// Verified in the function lab (tests/lab/CSelectListDraw_GetEntryNr.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CSelectListDraw_GetEntryNr(void* self, void* /*edx*/, uint32_t idx) {
    if (h2::rd<uint32_t>(self, 0x96) <= idx) return 0u;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + (idx * 9u) * 8u + 0x9Au;
}

} // namespace h2::impl
