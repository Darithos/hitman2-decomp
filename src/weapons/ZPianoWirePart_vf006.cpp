// ZPianoWirePart vtable slot 6 -- 0x005057E0 -- read the part's data from an input stream a1 into this+0x18 (byte) and this+0x19 (dword), only if the stream check passes.
//
//   uint32_t __thiscall ZPianoWirePart_vf006(ZPianoWirePart* this, void* a1);   // RET 4; EAX as below (full 32 bits)
//
// r = 0x0043BC30(this, a1)            -- __thiscall, 1 stack argument; only AL is tested
// if (AL(r) == 0) return r;           -- EAX = the whole result of that call (AL is 0, the upper bits are whatever the callee left)
// 0x0042BE20(a1, this + 0x18)         -- __thiscall on a1, 1 stack argument (a pointer into this); result ignored
// r2 = 0x0042BDE0(a1, this + 0x19)    -- __thiscall on a1, 1 stack argument (a pointer into this)
// return (r2 & 0xFFFFFF00) | 1        -- the original ends with `mov al,1`: AL = 1, bits 8..31 stay as the last call left them
// Verified in the function lab (tests/lab/ZPianoWirePart_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPianoWirePart_vf006(void* self, void* /*edx*/, void* a1) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043BC30, self, a1);
    if ((r & 0xFFu) == 0) return r;
    h2::callThis<uint32_t>(0x0042BE20, a1, static_cast<const void*>(static_cast<const uint8_t*>(self) + 0x18));
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDE0, a1, static_cast<const void*>(static_cast<const uint8_t*>(self) + 0x19));
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
