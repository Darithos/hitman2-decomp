// ZGeomBuffer_CheckBaseGeomPtr -- 0x004284C0 -- is the geom pointer below the end of the base geom block: (ptr - base) < limit, an unsigned compare.
//
//   uint32_t __thiscall ZGeomBuffer_CheckBaseGeomPtr(void* this, uint32_t ptr);     // RET 4
//
//   r1 = 0x004285E0([this+0x14], ptr);        // __thiscall, RET 4: `mov eax,[esp+4] ; sub eax,[ecx+4] ; ret 4` (writes all of EAX)
//   r2 = 0x005AE000([this+0x14]);              // __thiscall, plain RET: `mov eax,[ecx+0xC] ; ret` (writes all of EAX); [this+0x14] is RE-READ before this call
//   return (r2 & 0xFFFFFF00) | (r1 < r2);      // `cmp edi,eax ; setc al`: unsigned, only AL is written, so bits 8..31 are r2's
//
// EAX at the RET: AL = the carry of the compare, bits 8..31 = r2 (the 0x005AE000 result, still in EAX), NOT zero: `uint32_t`, not bool, the lab compares all 32 bits.
// Only caller: 0x0042228C, `jmp 0x004284C0` from a thunk (ZGeomBuffer wrapper with `xor al,al ; ret 4` on a null sub-object): same convention.
// Verified in the function lab (tests/lab/ZGeomBuffer_CheckBaseGeomPtr.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGeomBuffer_CheckBaseGeomPtr(void* self, void* /*edx*/, uint32_t ptr) {
    const uint32_t r1 = h2::callThis<uint32_t>(0x004285E0, h2::rdp(self, 0x14), ptr);
    const uint32_t r2 = h2::callThis<uint32_t>(0x005AE000, h2::rdp(self, 0x14));
    return (r2 & 0xFFFFFF00u) | (r1 < r2 ? 1u : 0u);
}

} // namespace h2::impl
