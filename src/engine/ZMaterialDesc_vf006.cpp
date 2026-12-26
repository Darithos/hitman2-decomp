// ZMaterialDesc vtable slot 6 -- 0x00445960 -- load the material description from a ZLoadGame stream: the ZGEOM base reader first, then ten dwords of the object, one by one.
//
//   uint32_t __thiscall ZMaterialDesc_vf006(ZMaterialDesc* this, ZLoadGame* stream);       // RET 4; EAX = (stream & 0xFFFFFF00) | 1 (a "bool" that is NOT a clean 0/1), see below
//
// 0x0043BC30(this, stream)               (__thiscall, RET 4: the ZGEOM slot-6 reader; ends with `mov al,1`; result ignored)
// then, for off in {0x18, 0x1C, 0x20, 0x3C, 0x30, 0x38, 0x34, 0x24, 0x28, 0x2C}:
//     0x0042BDE0(stream, this + off)                      (__thiscall on the stream, RET 4: operator>>(int*); reads 4 bytes into the unaligned dword this+off)
// return (r & 0xFFFFFF00) | 1            (`mov al,1` rewrites ONLY AL: bits 8..31 stay what the last 0x0042BDE0 call left)
//
// EAX AT THE RET: 0x0042BDE0 ends with `mov eax, esi` (ESI = its ECX = the stream) on its only path, so r = the stream pointer and the original returns (stream & 0xFFFFFF00) | 1.
// It always writes the whole of EAX (no preload thunk needed), and the 0x0043BC30 result is overwritten by the first 0x0042BDE0 call.
// Verified in the function lab (tests/lab/ZMaterialDesc_vf006.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMaterialDesc_vf006(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0043BC30, self, stream);
    static const uint8_t kOffsets[10] = {0x18, 0x1C, 0x20, 0x3C, 0x30, 0x38, 0x34, 0x24, 0x28, 0x2C};
    uint32_t r = 0;
    for (const uint8_t off : kOffsets) r = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + off);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
