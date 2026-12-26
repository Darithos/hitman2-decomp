// ZSTDOBJ vtable slot 3 -- 0x00455160 -- set flag 0x20 in the dword at +0x14 unless the type word of the +0xC object (dword at +0x23) is 0x200002; then tail-jump to 0x0043B920 (ZGEOM_vf003).
//
//   uint32_t __thiscall ZSTDOBJ_vf003(ZSTDOBJ* this);                              // RET 0 (the jump target's `ret`); EAX = the callee's EAX
//
//   if (*(uint32_t*)(*(void**)(this+0xC) + 0x23) != 0x200002) *(uint32_t*)(this+0x14) |= 0x20;
//   return 0x0043B920(this);                                                       // tail call; the callee is `mov eax,[ecx+0x14] ; shr eax,5 ; and al,1 ; ret`
//
// EAX AT THE RET: 0x0043B920 starts with `mov eax,[ecx+0x14]`, so it writes all of EAX on its only path (bits 8..31 = bits 13..31 of the flag dword, bit 0 = flag 0x20, bits 1..7 cleared):
// a plain call is exact (the caller's EAX never leaks).
// Verified in the function lab (tests/lab/ZSTDOBJ_vf003.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSTDOBJ_vf003(void* self, void* /*edx*/) {
    const void* const t = rdp(self, 0xC);
    if (rd<uint32_t>(t, 0x23) != 0x200002u) wr<uint32_t>(self, 0x14, rd<uint32_t>(self, 0x14) | 0x20u);
    return h2::callThis<uint32_t>(0x0043B920, self);
}

} // namespace h2::impl
