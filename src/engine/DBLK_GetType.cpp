// DBLK_GetType -- 0x005BF8E0 -- DBLK::GetType(): the type byte of the data block, 0xFF when the block is empty or its type byte is 0xFF, else the low six bits.
//
//   uint32_t __thiscall DBLK_GetType(void* this);        // plain RET, no stack argument (callers: `mov ecx,<dblk> ; call 0x005BF8E0 ; cmp al,2`: only AL is used)
//
//   if ([this+4] == 0) return 0xFF;                      // m_lLength == 0:  `mov eax,[ecx+4] ; test eax,eax ; jnz ; or al,0xFF` -> EAX = 0 | 0xFF = exactly 0x000000FF
//   p = [this+8] ;                                       // m_pDataBlock
//   b = *(uint8_t*)p ;                                   // `mov al,[eax]`: EAX = p with its low byte replaced by b
//   if (b == 0xFF) return (p & 0xFFFFFF00) | 0xFF ;      // `cmp al,0xff ; jnz ; or al,al ; ret`
//   return (p & 0xFFFFFF00) | (b & 0x3F) ;               // `and al,0x3f`
//
// EAX AT THE RET: bits 8..31 are those of the pointer [this+8] on the non-empty paths (only AL is written), a plain 0xFF on the empty path. The callers read AL only, but all 32 bits are
// reproduced. EAX is always written (`mov eax,[ecx+4]` first), so no entryEax.
// Verified in the function lab (tests/lab/DBLK_GetType.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall DBLK_GetType(void* self, void* /*edx*/) {
    if (h2::rd<uint32_t>(self, 4) == 0u) return 0xFFu;
    const uint32_t p = h2::rd<uint32_t>(self, 8);
    const uint8_t b = h2::rd<uint8_t>(h2::rdp(self, 8), 0);
    if (b == 0xFFu) return (p & 0xFFFFFF00u) | 0xFFu;
    return (p & 0xFFFFFF00u) | (b & 0x3Fu);
}

} // namespace h2::impl
