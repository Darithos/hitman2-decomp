// FUN_005ba940 -- 0x005BA940 -- is the value v one of the first n dwords stored at the start of this object? (n = the byte at this+0x1C; the table starts at this+0)
//
//   uint32_t __thiscall FUN_005ba940(void* this, uint32_t v);        // RET 4; EAX = 1 when found, else 0 (the FULL EAX, see below)
//
//   n = (uint8_t)this->0x1C;
//   for (i = 0; i < n; ++i) if (((uint32_t*)this)[i] == v) return 1;
//   return 0;
//
// EAX AT THE RET: `xor eax,eax` (EAX = i, the index) then `mov al,1` when found: i < n <= 255 so bits 8..31 of EAX are 0 and the result is exactly 1; not found: EAX = n (<= 255) then `xor al,al` = 0;
// n == 0: EAX = 0 from the `xor`, then `xor al,al` = 0. So the full EAX is 0 or 1 and a uint32_t return is exact (never a bool). Note the table overlaps the count byte from index 7 on (read as written).
// Convention from the asm (ECX read first, `RET 4`) and the callers (0x005BA742 etc. in FUN_005BA620: `push arg ; call`, no `add esp`): __thiscall, one stack argument.
// Verified in the function lab (tests/lab/FUN_005ba940.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ba940(void* self, void* /*edx*/, uint32_t v) {
    const uint32_t n = h2::rd<uint8_t>(self, 0x1C);
    for (uint32_t i = 0; i != n; ++i)
        if (h2::rd<uint32_t>(self, 4u * i) == v) return 1u;
    return 0u;
}

} // namespace h2::impl
