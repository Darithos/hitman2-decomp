// CSelectListDraw_GetStringNr -- 0x0055C450 -- address of the text of entry `idx`: entries are 0x48 bytes starting at this+0x9A, the text is the field at +4 of an entry. Returns the address of the
// empty-string global 0x006A537C when the list is empty (entry count [this+0x96] == 0). Referenced only from a vtable slot (0x0065CED4).
//
//   uint32_t __thiscall CSelectListDraw_GetStringNr(void* this, uint32_t idx);   // RET 4; EAX = a pointer, full EAX on every path
//
//   if ([this+0x96] == 0) return 0x006A537C;                 // `mov eax,0x6A537C`: the ADDRESS of a .data object (h2::gaddr), not read
//   p = this + idx*9*8 + 0x9A;                               // `lea eax,[eax+eax*8]` ; `lea eax,[ecx+eax*8+0x9a]` : 32-bit wrap-around arithmetic, idx is NOT range-checked
//   if (p == 0) return 0x006A537C;                           // the PS2 twin has the same null test (a leftover of `&entries[idx]` being tested for null)
//   return p + 4;
//
// The index is not compared with the count (GetEntryNr does that). PS2 twin: same logic with the PS2's 0x48-byte entries at +0x98.
// Global 0x006A537C: only its address is used (the test declares nothing).
// Verified in the function lab (tests/lab/CSelectListDraw_GetStringNr.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CSelectListDraw_GetStringNr(void* self, void* /*edx*/, uint32_t idx) {
    const uint32_t empty = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x006A537C)));
    if (h2::rd<uint32_t>(self, 0x96) == 0u) return empty;
    const uint32_t p = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + (idx * 9u) * 8u + 0x9Au;
    if (p == 0u) return empty;
    return p + 4u;
}

} // namespace h2::impl
