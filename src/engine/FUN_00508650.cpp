// FUN_00508650 -- 0x00508650 -- `++[this+0x245]` (counter at +0x245 (an odd offset)): `inc dword ptr [ecx+0x245] ; ret`.
//
//   uint32_t __thiscall FUN_00508650(void* this);   // plain RET, no stack argument; EAX is NEVER written: the caller's EAX comes back unchanged (`entryEax`)
//
//   [this+0x245] += 1;                    // an unaligned dword read-modify-write, wraps at 2^32; flags are not used by any caller
//   return entryEax;
// One direct caller: 0x0056F8C7 (`mov ecx,eax ; call 0x00508650 ; ret 4`, ECX = the level control; the caller returns EAX = ITS ECX = the entry EAX of this function, which is why EAX must survive).
// Verified in the function lab (tests/lab/FUN_00508650.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00508650(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x245, h2::rd<uint32_t>(self, 0x245) + 1u);
    return entryEax;
}

} // namespace h2::impl
