// ZFRAME vtable slot 5 -- 0x004C1060 -- write the frame to a save stream: the ZWINOBJ part first, then (if that reports success) the two ints at +0xC0 / +0xC4 and the 0x24-byte block at +0x98.
//
//   uint32_t __thiscall ZFRAME_vf005(ZFRAME* this, ZSaveGame* stream);       // RET 4; EAX depends on the path, see below
//
// r = callThis(0x004B98F0, this, stream)                         // ZWINOBJ_vf005, __thiscall, RET 4; only AL is tested
// if (AL(r) == 0) return r;                                      // EAX = the callee's full EAX (`pop edi; pop esi; ret 4`); with the real callee unreachable (it always ends in `mov al,1`)
// callThis(0x0042BDC0, stream, dword [this+0xC0])                // operator<<(int): __thiscall, RET 4; the field is read AFTER the first call
// callThis(0x0042BDC0, stream, dword [this+0xC4])                // read AFTER the previous call
// r2 = stream.vf4(this + 0x98, 0x24)                             // `call [edx+0x10]` (slot 4: write raw bytes (pointer, byte count)); the stream's vtable pointer is read AFTER the previous call
// return (r2 & 0xFFFFFF00) | 1                                   // `mov al,1` rewrites ONLY AL: bits 8..31 are those of the virtual call's EAX (NOT a clean bool: uint32_t)
//
// Callee EAX audit: the stream is a ZSaveGame, whose slot 4 is 0x0042AE50 -> 0x0042AAD0 (every path writes EAX, single `ret 8` preceded by `mov eax,edx`; see the ZSaveGame_Add
// waiver in data/callee_eax_waivers.json), so r2 never depends on the EAX at the call. 0x004B98F0 ends in `mov al,1` after its own virtual call and its early path is not
// reachable; its result only matters through AL == 0, so no entryEax / preload thunk is needed.
// Verified in the function lab (tests/lab/ZFRAME_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZFRAME_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x004B98F0, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0xC0));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0xC4));
    const uint32_t r2 = h2::vcall<uint32_t>(stream, 4, static_cast<const void*>(static_cast<uint8_t*>(self) + 0x98), 0x24u);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
