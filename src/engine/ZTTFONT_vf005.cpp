// ZTTFONT vtable slot 5 -- 0x004C3DA0 -- write the object to a stream: the ZWINOBJ part (0x004B98F0); only if that reports success (AL != 0), also the dword at +0x98.
//
//   uint32_t __thiscall ZTTFONT_vf005(ZTTFONT* this, ZSaveGame* stream);     // RET 4
//
// r = callThis(0x004B98F0, this, stream)                           (ZWINOBJ_vf005, RET 4)
// if (AL(r) == 0) return r;                                        (only AL is tested; the original leaves the full EAX of the callee: `pop edi ; pop esi ; ret 4`)
// r2 = callThis(0x0042BDC0, stream, *(uint32_t*)(this + 0x98))     (operator<<(ZSaveGame*, int), RET 4; returns the stream pointer; `mov eax,[esi+0x98]` is the value pushed)
// return (r2 & 0xFFFFFF00) | 1                                     (`mov al,1` after the call: EAX bits 8..31 are the callee's result, AL = 1)
// The callee 0x0042BDC0 ends in `mov eax,esi ; pop esi ; ret 4` (ESI = ECX = the stream) on its only path, so r2 never depends on the caller's EAX (no entryEax / thunk needed).
// The original EAX is therefore (stream & 0xFFFFFF00) | 1 on the success path.
// Verified in the function lab (tests/lab/ZTTFONT_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTTFONT_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x004B98F0, self, stream);
    if ((r & 0xFFu) == 0) return r;
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x98));
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
