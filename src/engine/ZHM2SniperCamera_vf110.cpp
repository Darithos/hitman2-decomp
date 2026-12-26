// ZHM2SniperCamera vtable slot 110 -- 0x004F3470 -- load the sniper camera from a property stream.
//
//   uint32_t __thiscall ZHM2SniperCamera_vf110(ZHM2SniperCamera* this, void* stream);     // RET 4; EAX = 5 (a full `mov eax,5`)
//
// 0x004300F0(this, stream)                       (__thiscall, ZCAMERA::vf110 base load; result ignored)
// 0x005C0240(stream, this + 0x1EC, 1)            (__thiscall on the stream; a bare `jmp 0x005C0460` thunk: read 1 int into this+0x1EC; result ignored)
// 0x005BF900(stream)                             (__thiscall, no stack args: skip the rest of the record; result ignored)
// this.vf136(rect)  with rect = { 0, 0, 1.0f, 1.0f }  (slot 0x220 / 4; ZCAMERA::vf136 reads the four dwords)
// this[0x14] |= 5 (re-read after the vf136 call);  this[0x2C] = 5;  *(uint8_t*)(this + 0x1C2) = 0;  return 5;
//
// EAX AT THE RET: `mov eax,5` is the last write of EAX (after every call), so the result is the constant 5 whatever the callees leave in EAX.
// R2: the original reserves `sub esp,0x10` and passes the address of that 16-byte region as the vf136 argument: rect[4] (16 bytes) is exactly that room.
// Verified in the function lab (tests/lab/ZHM2SniperCamera_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHM2SniperCamera_vf110(void* self, void* /*edx*/, void* stream) {
    uint32_t rect[4];                                           // the original's `sub esp,0x10` frame, 16 bytes
    h2::callThis<uint32_t>(0x004300F0, self, stream);
    h2::callThis<uint32_t>(0x005C0240, stream, static_cast<uint8_t*>(self) + 0x1EC, 1u);
    h2::callThis<uint32_t>(0x005BF900, stream);
    rect[0] = 0u;
    rect[1] = 0u;
    rect[2] = 0x3F800000u;                                      // 1.0f
    rect[3] = 0x3F800000u;                                      // 1.0f
    h2::vcall<uint32_t>(self, 136, static_cast<void*>(rect));
    const uint32_t flags = rd<uint32_t>(self, 0x14) | 5u;       // re-read after the call
    wr<uint32_t>(self, 0x2C, 5u);
    wr<uint32_t>(self, 0x14, flags);
    wr<uint8_t>(self, 0x1C2, 0);
    return 5u;
}

} // namespace h2::impl
