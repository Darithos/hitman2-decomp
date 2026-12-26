// ZCoverBlock vtable slot 5 -- 0x0050F5D0 -- save-game writer: run the base writer, then, when it says OK, write the two 12-byte vectors at this+0x25 and this+0x31 to the stream.
//
//   uint32_t __thiscall ZCoverBlock_vf005(ZCoverBlock* this, void* stream);     // RET 4; EAX: see below (the true path leaves AL = 1 with the upper 24 bits of the last stream operator's EAX)
//
// r = 0x0050EDB0(this, stream)                 (base writer = ZWaypointCover_vf005, __thiscall, 1 stack arg, RET 4; only AL is tested)
// if (AL(r) == 0) return r;                    (EAX is left exactly as the base writer returned it)
// 0x0042BE80(stream, this + 0x25)              (operator<<(ZSaveGame*, float[3]): __thiscall on the stream, 1 stack arg, RET 4; result ignored)
// r2 = 0x0042BE80(stream, this + 0x31)
// return (r2 & 0xFFFFFF00) | 1;                (`mov al,1` after the last call: bits 8..31 are the second operator<< result)
//
// EAX: both callees were read in the asm. 0x0042BE80 ends with `mov eax,esi` (= the stream, ECX at its entry) on its only path, so it writes EAX completely whatever EAX was at the call; the
// result is passed on as the call returns it (the reimplementation keeps r2 and ORs 1 into its low byte). 0x0050EDB0 (ZWaypointCover_vf005) calls 0x0043BBF0 (always returns AL = 1 after
// operator<< calls that return the stream in EAX) and 0x0042BE00 (`mov eax,esi`), and finishes with `mov al,1` in the same way, so its EAX is a function of its arguments only and never of the
// EAX at the call: no entry-EAX preload is needed. (The false path is therefore never taken in the real game, but it is reproduced.)
// Verified in the function lab (tests/lab/ZCoverBlock_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCoverBlock_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x0050EDB0, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x0042BE80, stream, static_cast<uint8_t*>(self) + 0x25);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BE80, stream, static_cast<uint8_t*>(self) + 0x31);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
