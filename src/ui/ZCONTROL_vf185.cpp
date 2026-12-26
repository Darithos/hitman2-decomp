// ZCONTROL::vf185 -- 0x004BFB40 -- vf180(1) unless this->0x70 == 0x20.
//
//   uint32_t __thiscall ZCONTROL_vf185(ZCONTROL* this);                                               // RET; RETURNS EAX (callers read it): see below
//
// if (this->0x70 != 0x20) return this.vf180(1);        // EAX = the result of the vf180 call, passed straight through
// else                    return <caller's EAX>;       // the early RET never writes EAX: `entryEax` (the hook stub passes the caller's EAX in the 2nd parameter)
// Verified in the function lab (tests/lab/ZCONTROL_vf185.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCONTROL_vf185(void* self, uint32_t entryEax) {
    if (rd<uint32_t>(self, 0x70) == 0x20u) return entryEax;
    return h2::vcall<uint32_t>(self, 180, 1u);
}

} // namespace h2::impl
