// ZMaterialDesc vtable slot 5 -- 0x004459F0 -- save the material description to a ZSaveGame stream: the ZGEOM base writer first, then ten dwords of the object, one by one.
//
//   uint32_t __thiscall ZMaterialDesc_vf005(ZMaterialDesc* this, ZSaveGame* stream);       // RET 4; EAX = (stream & 0xFFFFFF00) | 1 (a "bool" that is NOT a clean 0/1), see below
//
// 0x0043BBF0(this, stream)               (__thiscall, RET 4: the ZGEOM slot-5 writer; ends with `mov al,1`; result ignored)
// then, for off in {0x18, 0x1C, 0x20, 0x3C, 0x30, 0x38, 0x34, 0x24, 0x28, 0x2C}:
//     0x0042BDC0(stream, *(uint32_t*)(this + off))        (__thiscall on the stream, RET 4: operator<<(int); the value is READ FROM THE OBJECT right before each call)
// return (r & 0xFFFFFF00) | 1            (`mov al,1` rewrites ONLY AL: bits 8..31 stay what the last 0x0042BDC0 call left)
//
// EAX AT THE RET: 0x0042BDC0 ends with `mov eax, esi` (ESI = its ECX = the stream) on its only path, so r = the stream pointer and the original returns (stream & 0xFFFFFF00) | 1.
// It always writes the whole of EAX (no preload thunk needed), and the 0x0043BBF0 result is overwritten by the first 0x0042BDC0 call.
// Verified in the function lab (tests/lab/ZMaterialDesc_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMaterialDesc_vf005(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0043BBF0, self, stream);
    static const uint8_t kOffsets[10] = {0x18, 0x1C, 0x20, 0x3C, 0x30, 0x38, 0x34, 0x24, 0x28, 0x2C};
    uint32_t r = 0;
    for (const uint8_t off : kOffsets) r = h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, off));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
