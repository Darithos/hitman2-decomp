// ZROOM_SetFogColor -- 0x0044E480 -- store a colour with its red and blue bytes swapped (0x00RRGGBB <-> 0x00BBGGRR style, alpha and green kept) at +0x93.
//
//   uint32_t __thiscall ZROOM_SetFogColor(void* this, uint32_t color);       // RET 4
//
//   [this+0x93] = (color & 0xFF00FF00) | ((color & 0xFF) << 16) | ((color >> 16) & 0xFF);       // unaligned dword store
//   return color & 0xFF00FF00;                                                                    // EAX = the masked copy (`and eax,0xff00ff00` is the last write to EAX)
//
// EAX at the RET is NOT the stored value: it is `color & 0xFF00FF00` (EDX holds the combined value). Callers: 0x0049191D, 0x00491C72 (SetCamera), 0x004301F8, 0x004C6F51.
// Verified in the function lab (tests/lab/ZROOM_SetFogColor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZROOM_SetFogColor(void* self, void* /*edx*/, uint32_t color) {
    const uint32_t keep = color & 0xFF00FF00u;
    const uint32_t swapped = ((color >> 16) & 0xFFu) | ((color & 0xFFu) << 16) | keep;
    h2::wr<uint32_t>(self, 0x93, swapped);
    return keep;
}

} // namespace h2::impl
