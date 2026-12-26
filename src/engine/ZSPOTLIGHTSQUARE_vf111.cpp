// ZSPOTLIGHTSQUARE vtable slot 111 -- 0x00443300 -- run the base (ZLIGHT) slot-111 method 0x00442CE0 on the argument, then return the result of virtual slot 115 called with 0x00800020.
//
//   uint32_t __thiscall ZSPOTLIGHTSQUARE_vf111(ZSPOTLIGHTSQUARE* this, void* other);          // RET 4; EAX = the result of the LAST call (virtual slot 115), the full register
//
// 0x00442CE0(this, other)                (__thiscall, RET 4; result ignored: the next call overwrites EAX)
// return this->vtbl[115](this, 0x00800020)        (`mov edx,[esi]` AFTER the first call: the vtable pointer is re-read from memory; displacement 0x1CC / 4 = 115)
//
// EAX AT THE RET: whatever the virtual method leaves in EAX. Slot 115 is 0x0043E880 in the vtable of every class that has that slot (checked in data/vtables_raw.json: 114 of 114,
// ZSPOTLIGHTSQUARE, ZGateLightSquareSpot, ZGateLightSquareSpotMaster included): it starts with `mov eax,[ecx+0xC]`, so it always writes all of EAX; it ends with `xor al,al`
// (EAX = 0) or `mov al,1` (EAX = (node pointer & 0xFFFFFF00) | 1). The reimplementation returns the full register of the virtual call unchanged (never a bool) -- no preload
// thunk is needed.
// Verified in the function lab (tests/lab/ZSPOTLIGHTSQUARE_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSPOTLIGHTSQUARE_vf111(void* self, void* /*edx*/, void* other) {
    h2::callThis<uint32_t>(0x00442CE0, self, other);
    return h2::vcall<uint32_t>(self, 115, 0x00800020u);
}

} // namespace h2::impl
