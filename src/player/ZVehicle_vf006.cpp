// ZVehicle::vf006 -- 0x00595370 -- load-game handler: run the base load 0x005922B0; when it reports success read five ZVehicle fields from the stream.
//
//   uint32_t __thiscall ZVehicle_vf006(ZVehicle* this, ZLoadGame* stream);   // RET 4; AL = success flag
//
// r = 0x005922B0(this, stream)           (__thiscall, RET 4; ZMoveOnSpline's load; only AL is tested)
// if ((r & 0xFF) == 0) return r;         EAX at that ret is the callee's FULL EAX (AL = 0, bits 8..31 are whatever the callee left)
// stream.vf6(this+0x1A3, 4)              (virtual call, slot 6 = [vtable+0x18], 2 stack args: ptr, byte count; result ignored)
// 0x0042BEA0(stream, this+0x1A8)         (ZLoadGame::operator>>(float&),  __thiscall, RET 4; returns the stream)
// 0x0042BEA0(stream, this+0x1B4)
// 0x0042BDE0(stream, this+0x1C0)         (ZLoadGame::operator>>(int&),    __thiscall, RET 4)
// 0x0042BDE0(stream, this+0x25A)
// last = 0x0042BE20(stream, this+0x1A7)  (ZLoadGame::operator>>(bool&),   __thiscall, RET 4; returns the stream)
// return (last & 0xFFFFFF00) | 1;        `mov al, 1` after the last call: the upper 24 bits of EAX are the last callee's (the stream pointer's), AL = 1
// Verified in the function lab (tests/lab/ZVehicle_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZVehicle_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t r = h2::callThis<uint32_t>(0x005922B0, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    h2::vcall<void>(stream, 6, me + 0x1A3u, 4u);
    h2::callThis<void>(0x0042BEA0, stream, me + 0x1A8u);
    h2::callThis<void>(0x0042BEA0, stream, me + 0x1B4u);
    h2::callThis<void>(0x0042BDE0, stream, me + 0x1C0u);
    h2::callThis<void>(0x0042BDE0, stream, me + 0x25Au);
    const uint32_t last = h2::callThis<uint32_t>(0x0042BE20, stream, me + 0x1A7u);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
