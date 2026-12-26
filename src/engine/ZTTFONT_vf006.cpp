// ZTTFONT vtable slot 6 -- 0x004C3DD0 -- read the object from a stream: the ZWINOBJ part (0x004B9980); only if that reports success (AL != 0), also read the dword for +0x98 (0x004C3BB0).
//
//   uint32_t __thiscall ZTTFONT_vf006(ZTTFONT* this, ZLoadGame* stream);     // RET 4
//
// r = callThis(0x004B9980, this, stream)                           (ZWINOBJ_vf006, RET 4)
// if (AL(r) == 0) return r;                                        (only AL is tested; the original leaves the full EAX of the callee: `pop edi ; pop esi ; ret 4`)
// uint32_t v = (uint32_t)stream;                                   (the original's `v` is the caller's stack slot that held the `stream` argument: if the read below does not
//                                                                   write it, the original goes on with the stream pointer as the value)
// callThis(0x0042BDE0, stream, &v)                                 (operator>>(ZLoadGame*, int*), RET 4: reads one int into v; the original reuses its own argument slot as `v`)
// r2 = callThis(0x004C3BB0, this, v)                               (ZTTFONT setter, RET 4; stores v at +0x98 and derives +0x9C/+0xA0/+0xA4; ends in `add eax,0x18`: EAX is fully written)
// return (r2 & 0xFFFFFF00) | 1                                     (`mov al,1` after the call: EAX bits 8..31 are the callee's result, AL = 1)
// R2: the callee 0x0042BDE0 reads exactly 4 bytes into v (vcall slot 6 with count 4), the original's slot is the 4-byte argument slot.
// The callee 0x004C3BB0 writes EAX completely (`mov eax,[esp+4]` ... `add eax,ecx` / `add eax,0x18`), so r2 never depends on the caller's EAX (no entryEax / thunk needed).
// Verified in the function lab (tests/lab/ZTTFONT_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTTFONT_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x004B9980, self, stream);
    if ((r & 0xFFu) == 0) return r;
    uint32_t v = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    h2::callThis<uint32_t>(0x0042BDE0, stream, &v);
    const uint32_t r2 = h2::callThis<uint32_t>(0x004C3BB0, self, v);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
