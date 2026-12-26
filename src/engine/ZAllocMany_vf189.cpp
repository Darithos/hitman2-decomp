// ZAllocMany::vf189 -- 0x0042C790 -- set bit 0 of the dword at this+8.
//
//   uint32_t __thiscall ZAllocMany_vf189(ZAllocMany* this);                    // RET; EAX = the CALLER's EAX on entry (see below)
//
// this->0x8 |= 1;
// EAX at the RET: `or dword ptr [ecx+8],1 ; ret` never writes EAX, so the caller's EAX comes back unchanged -> second parameter `uint32_t entryEax`
// (the hook stub copies the caller's EAX into EDX) and `return entryEax`.
// Verified in the function lab (tests/lab/ZAllocMany_vf189.cpp) through lab::EaxThunk with a random entry EAX, all 32 bits compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZAllocMany_vf189(void* self, uint32_t entryEax) {
    wr<uint32_t>(self, 0x8, rd<uint32_t>(self, 0x8) | 1u);
    return entryEax;
}

} // namespace h2::impl
