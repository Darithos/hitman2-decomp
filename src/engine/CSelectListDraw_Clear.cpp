// CSelectListDraw_Clear -- 0x0055B7B0 -- empty the select list: zero the entry count, the "highlight" byte and three dwords of selection state. Referenced only from a vtable slot (0x0065CEF8,
// slot 58 = (0x65CEF8 - 0x65CE10) / 4 of the vtable 0x0065CE10 that the CSelectListDraw constructor stores into [this]).
//
//   uint32_t __thiscall CSelectListDraw_Clear(void* this);   // plain RET, no stack argument; EAX = 0 (`xor eax,eax` is the first instruction and EAX is not written again: all of EAX)
//
//   [this+0x96]   = 0;      // dword: entry count (the entries start at +0x9A, 0x48 bytes each: see GetEntryNr / GetStringNr)
//   [this+0x276B] = 0;      // byte (AL of the zeroed EAX): the highlight flag toggled by ToggleHighlight
//   [this+0x26A2] = 0;      // dword
//   [this+0x26AA] = 0;      // dword: the selected index (GetSelected / Close pass it to slot 50)
//   [this+0x26A6] = 0;      // dword
//
// The three dwords at 0x26A2 / 0x26A6 / 0x26AA are adjacent, non-overlapping. PS2 twin (CSelectListDraw::Clear): the same five stores at the PS2's offsets (a few bytes higher for the late ones).
// Verified in the function lab (tests/lab/CSelectListDraw_Clear.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CSelectListDraw_Clear(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x96, 0u);
    h2::wr<uint8_t>(self, 0x276B, 0u);
    h2::wr<uint32_t>(self, 0x26A2, 0u);
    h2::wr<uint32_t>(self, 0x26AA, 0u);
    h2::wr<uint32_t>(self, 0x26A6, 0u);
    return 0u;
}

} // namespace h2::impl
