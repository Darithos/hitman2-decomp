// FUN_00429f70 -- 0x00429F70 -- vtable slot (data 0x0063F61C, no direct caller): take a record from the pool at this+0x2D (0x005C1BA0), initialise it (+0 = 0, +4 = 1) and return its index
// (byte distance from the base pointer at this+0x1D, in dwords).
//
//   uint32_t __thiscall FUN_00429f70(void* this, uint32_t unused);     // RET 4: ONE stack argument that the body never reads; EAX = 0 or the index, all of EAX
//
//   p = 0x005C1BA0([this+0x2D]);                                // __thiscall, plain RET, no stack argument; ECX = the unaligned dword at this+0x2D (a sub-object pointer); returns a pointer or 0
//   if (p == 0) return 0;                                       // EAX = 0 (the tested value)
//   [p] = 0;  [p+4] = 1;
//   return (p - [this+0x1D]) >> 2;                              // logical shift: `sub eax,[esi+0x1d] ; shr eax,2`
//
// Convention: __thiscall (ECX = this, read first), `RET 4` although the argument is unused (it is a virtual slot; the data reference 0x0063F61C is the only one). The callee's result is only
// used as a pointer and tested with `test eax,eax` (full register). The reads of this+0x1D happen after the two stores, as in the original.
// Verified in the function lab (tests/lab/FUN_00429f70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00429f70(void* self, void* /*edx*/, uint32_t /*unused*/) {
    const uint32_t p = h2::callThis<uint32_t>(0x005C1BA0, h2::rdp(self, 0x2d));
    if (p == 0u) return 0u;
    void* const rec = reinterpret_cast<void*>(static_cast<uintptr_t>(p));
    h2::wr<uint32_t>(rec, 0, 0u);
    h2::wr<uint32_t>(rec, 4, 1u);
    return (p - h2::rd<uint32_t>(self, 0x1d)) >> 2;
}

} // namespace h2::impl
