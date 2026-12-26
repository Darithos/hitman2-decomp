// FUN_005e79e0 -- 0x005E79E0 -- SDL engine: address of a 8-byte table record selected by a 16-bit index with a flag bit (0x4000).
//
//   uint32_t __thiscall FUN_005e79e0(void* this, uint32_t idx);      // RET 4; callers e.g. 0x005D7CE4 (`push eax ; mov ecx,esi ; call`; EAX used as a record pointer)
//
//   if (idx & 0x4000) return [this+0x2A] + ( (uint16)[this+0x98] + (int32)(int16)idx ) * 8;   // `test ah,0x40` ; movzx edx,word ; movsx eax,ax ; lea eax,[ecx+edx*8]
//   return [this+0x1E] + (uint16)(~(idx | 0x4000)) * 8;                                     // `or eax,0x4000 ; not eax ; xor edx,edx ; mov dx,ax ; lea eax,[eax+edx*8]`
// EAX at the RET: the computed address, all of EAX on both paths (the fields at +0x2A / +0x1E are unaligned dwords of a packed struct).
// Verified in the function lab (tests/lab/FUN_005e79e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e79e0(void* self, void* /*edx*/, uint32_t idx) {
    if (idx & 0x4000u) {
        uint32_t edx = h2::rd<uint16_t>(self, 0x98);
        const uint32_t ecx = h2::rd<uint32_t>(self, 0x2A);
        edx += static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(idx)));
        return ecx + edx * 8u;
    }
    const uint32_t notv = ~(idx | 0x4000u);
    return h2::rd<uint32_t>(self, 0x1E) + (notv & 0xFFFFu) * 8u;
}

} // namespace h2::impl
