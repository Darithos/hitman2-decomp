// ZPianoWirePart vtable slot 5 -- 0x005057A0 -- write the part's data to an output stream a1 (byte at this+0x18, then dword at this+0x19), only if the stream check passes.
//
//   uint32_t __thiscall ZPianoWirePart_vf005(ZPianoWirePart* this, void* a1);   // RET 4; EAX as below (full 32 bits)
//
// r = 0x0043BBF0(this, a1)            -- __thiscall, 1 stack argument; only AL is tested
// if (AL(r) == 0) return r;           -- EAX = the whole result of that call (AL is 0, the upper bits are whatever the callee left)
// 0x0042BE00(a1, (uint32_t)byte[this+0x18])   -- __thiscall on a1, 1 stack argument (the byte zero-extended); result ignored
// r2 = 0x0042BDC0(a1, dword[this+0x19])       -- __thiscall on a1, 1 stack argument; the dword is read AFTER the previous call returned
// return (r2 & 0xFFFFFF00) | 1        -- the original ends with `mov al,1`: AL = 1, bits 8..31 stay as the last call left them
// Verified in the function lab (tests/lab/ZPianoWirePart_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPianoWirePart_vf005(void* self, void* /*edx*/, void* a1) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043BBF0, self, a1);
    if ((r & 0xFFu) == 0) return r;
    const uint32_t b = rd<uint8_t>(self, 0x18);
    h2::callThis<uint32_t>(0x0042BE00, a1, b);
    const uint32_t d = rd<uint32_t>(self, 0x19);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDC0, a1, d);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
