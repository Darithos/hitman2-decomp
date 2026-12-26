// ZVehicle vtable slot 5 -- 0x005952F0 -- save-game handler: run the base save 0x005920B0; when it reports success write five ZVehicle fields to the stream.
//
//   uint32_t __thiscall ZVehicle_vf005(ZVehicle* this, ZSaveGame* stream);   // RET 4; AL = success flag, see below for the rest of EAX
//
// r = 0x005920B0(this, stream)           (__thiscall, RET 4; ZMoveOnSpline's save; only AL is tested)
// if ((r & 0xFF) == 0) return r;         EAX at that ret is the callee's FULL EAX (AL = 0, bits 8..31 are whatever the callee left)
// stream.vf4(this+0x1A3, 4)              (virtual call, slot 4 = [vtable+0x10], 2 stack args: ptr, byte count; result ignored)
// 0x0042BE80(stream, this+0x1A8)         (ZSaveGame::operator<<(float*),  __thiscall, RET 4; returns the stream)
// 0x0042BE80(stream, this+0x1B4)
// 0x0042BDC0(stream, this[0x1C0])        (ZSaveGame::operator<<(int),     __thiscall, RET 4; the dword VALUE is passed)
// 0x0042BDC0(stream, this[0x25A])
// last = 0x0042BE00(stream, this[0x1A7]) (ZSaveGame::operator<<(bool),    __thiscall, RET 4; returns the stream; the byte is passed zero-extended)
// return (last & 0xFFFFFF00) | 1;        `mov al, 1` after the last call: the upper 24 bits of EAX are the last callee's (the stream pointer's), AL = 1
// Every operator<< callee ends with `mov eax, esi` (verified in the exe), so EAX is always fully written by `last`; the field values are read right before each call.
// Verified in the function lab (tests/lab/ZVehicle_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZVehicle_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t r = h2::callThis<uint32_t>(0x005920B0, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    h2::vcall<void>(stream, 4, me + 0x1A3u, 4u);
    h2::callThis<void>(0x0042BE80, stream, me + 0x1A8u);
    h2::callThis<void>(0x0042BE80, stream, me + 0x1B4u);
    h2::callThis<void>(0x0042BDC0, stream, rd<uint32_t>(self, 0x1C0));
    h2::callThis<void>(0x0042BDC0, stream, rd<uint32_t>(self, 0x25A));
    const uint32_t last = h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x1A7)));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
