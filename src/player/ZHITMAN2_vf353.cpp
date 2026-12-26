// ZHITMAN2_vf353 -- 0x0051DDF0 -- increments the (unaligned) dword at this+0x11C7.
//
//   uint32_t __thiscall ZHITMAN2_vf353(void* this);   // RET
//
// EAX at return: EAX is never written: it is the CALLER's EAX on entry -> `entryEax`.
// Verified in the function lab (tests/lab/ZHITMAN2_vf353.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZHITMAN2_vf353(void* self, uint32_t entryEax) {
    wr<uint32_t>(self, 0x11C7, rd<uint32_t>(self, 0x11C7) + 1u);
    return entryEax;
}

} // namespace h2::impl
