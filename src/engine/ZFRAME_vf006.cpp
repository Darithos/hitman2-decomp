// ZFRAME vtable slot 6 -- 0x004C10B0 -- read the frame from a load stream: the ZWINOBJ part first, then (if that reports success) the two ints at +0xC0 / +0xC4 and the
// 0x24-byte block at +0x98, then vf138-style refresh through vtable slot 138 and a rebuild of the frame (0x004C1120).
//
//   uint32_t __thiscall ZFRAME_vf006(ZFRAME* this, ZLoadGame* stream);       // RET 4; EAX depends on the path, see below
//
// r = callThis(0x004B9980, this, stream)                         // ZWINOBJ_vf006, __thiscall, RET 4; only AL is tested
// if (AL(r) == 0) return r;                                      // EAX = the callee's full EAX (`pop edi; pop esi; ret 4`); with the real callee unreachable (it always ends in `mov al,1`)
// callThis(0x0042BDE0, stream, this + 0xC0)                      // operator>>(int*): __thiscall, RET 4
// callThis(0x0042BDE0, stream, this + 0xC4)
// stream.vf6(this + 0x98, 0x24)                                  // `call [edx+0x18]` (slot 6: read raw bytes (pointer, byte count)); the stream's vtable pointer is read AFTER the previous call
// this.vf138x()                                                  // `call [edx+0x228]` (slot 0x228/4 = 138), the vtable pointer of THIS is read AFTER the stream call; no stack args, result ignored
// r3 = callThis(0x004C1120, this)                                // __thiscall, no stack args, plain RET
// return (r3 & 0xFFFFFF00) | 1                                   // `mov al,1` rewrites ONLY AL: bits 8..31 are those of the 0x004C1120 result (NOT a clean bool: uint32_t)
//
// Callee EAX audit: 0x004C1120 is entered with EAX dead (its first EAX use is `mov eax,[esi]` at 0x004C1131, before any call or ret), so r3 never depends on the caller's EAX.
// 0x004B9980 ends in `mov al,1` and its AL == 0 path is only the result of 0x0043BC30 (which always ends in `mov al,1`): not reachable with the real callees, and it is only
// returned verbatim there, so no entryEax / preload thunk is needed.
// Verified in the function lab (tests/lab/ZFRAME_vf006.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZFRAME_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x004B9980, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<void*>(static_cast<uint8_t*>(self) + 0xC0));
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<void*>(static_cast<uint8_t*>(self) + 0xC4));
    h2::vcall<uint32_t>(stream, 6, static_cast<void*>(static_cast<uint8_t*>(self) + 0x98), 0x24u);
    h2::vcall<uint32_t>(self, 0x228 / 4);
    const uint32_t r3 = h2::callThis<uint32_t>(0x004C1120, self);
    return (r3 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
