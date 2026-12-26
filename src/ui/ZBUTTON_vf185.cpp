// ZBUTTON::vf185 -- 0x004BECB0 -- vf180(1) unless this->0x70 == 0x20 or this->0xA4 == 1.
//
//   uint32_t __thiscall ZBUTTON_vf185(ZBUTTON* this);                                                 // RET; RETURNS the vf180 result, or the CALLER's EAX on the two early exits
//
// if (this->0x70 != 0x20 && this->0xA4 != 1) return this.vf180(1);  return <caller's EAX>;
// EAX AUDIT (ENTRY-EAX): the original only compares until it calls vf180; on both early `ret`s EAX is never written (the caller's EAX comes back unchanged),
// otherwise the vf180 result passes straight through. The second parameter is `entryEax` (the hook stub passes the caller's EAX in it).
// Verified in the function lab (tests/lab/ZBUTTON_vf185.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBUTTON_vf185(void* self, uint32_t entryEax) {
    if (rd<uint32_t>(self, 0x70) == 0x20u) return entryEax;
    if (rd<uint32_t>(self, 0xA4) == 1u) return entryEax;
    return h2::vcall<uint32_t>(self, 180, 1u);
}

} // namespace h2::impl
