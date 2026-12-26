// FUN_005e75b0 -- 0x005E75B0 -- SDL engine: `return [[this+0x84]+0x38] + [this+0x8C]` (a base pointer of the current segment plus an offset).
//
//   uint32_t __thiscall FUN_005e75b0(void* this);       // plain RET, no stack argument (caller 0x005DBF84: `mov ecx,esi ; call`, EAX is then dereferenced)
//
// EAX at the RET: the sum, all of EAX (`mov eax,[..] ; mov eax,[eax+0x38] ; add eax,[ecx+0x8C]`). Verified in the function lab (tests/lab/FUN_005e75b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e75b0(void* self, void* /*edx*/) {
    const void* seg = h2::rdp(self, 0x84);
    const uint32_t base = h2::rd<uint32_t>(seg, 0x38);
    return base + h2::rd<uint32_t>(self, 0x8C);
}

} // namespace h2::impl
