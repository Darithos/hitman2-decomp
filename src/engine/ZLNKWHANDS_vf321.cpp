// ZLNKWHANDS::vf321 -- 0x00484960 -- pass the dword at this+0x269+4*index (index clamped to 0..3, field unaligned) and 5 to vf135.
//
//   uint32_t __thiscall ZLNKWHANDS_vf321(ZLNKWHANDS* this, int32_t index);                                     // RET 4; RETURNS what vf135 returns in EAX (callers read it)
//
// if (index < 0) index = 0;  else if (index > 3) index = 3;                                            // signed
// return this.vf135(*(uint32_t*)(this + 0x269 + 4 * index), 5);
// (It was `void` until 2026-10-11: the CALL is the last instruction before the RET, so the callee's EAX stays in EAX. vf135 of every ZLNKWHANDS class is 0x0047F050,
// which overwrites EAX (MOV EAX,[ECX]) before it forwards to vf133 and returns that result, so a plain call returns exactly what the original returns; the EAX the
// original holds at the call (the dword just loaded) cannot reach the result.)
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf321.cpp), full EAX compared. Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKWHANDS_vf321(void* self, void* /*edx*/, int32_t index) {
    if (index < 0) index = 0;
    else if (index > 3) index = 3;
    return h2::vcall<uint32_t>(self, 135, rd<uint32_t>(self, 0x269 + static_cast<uintptr_t>(index) * 4u), 5u);
}

} // namespace h2::impl
