// ZMaterialDesc vtable slot 110 -- 0x00445820 -- read the material's properties from a property stream into the object, then set/clear the object's flag bits.
//
//   uint32_t __thiscall ZMaterialDesc_vf110(ZMaterialDesc* this, void* stream);     // RET 4; EAX = the result of the LAST call (0x005BBFA0 on the object at this+0x8), see below
//
// 0x0047E340(this, stream)                          (__thiscall, one stack arg, RET 4 (a bare `ret 4` stub); result ignored)
// each read is  0x005C0240(stream, dest, 1) / 0x005C0150(...) / 0x005C0460(...)   (__thiscall on the stream, RET 8: read ONE value into the dest dword; results ignored):
//   0x005C0240(stream, this + 0x18, 1);  0x005C0240(stream, this + 0x1C, 1);  0x005C0240(stream, this + 0x20, 1);  0x005C0240(stream, this + 0x3C, 1);  0x005C0240(stream, this + 0x30, 1);
//   0x005C0150(stream, this + 0x38, 1);
//   0x005C0460(stream, this + 0x34, 1);
//   0x005C0240(stream, this + 0x24, 1);
// r = 0x005BF8E0(stream)                            (__thiscall on the stream, no stack args; only AL is tested)
// if (AL(r) == 8) { 0x005C0240(stream, this + 0x28, 1);  0x005C0240(stream, this + 0x2C, 1); }
// 0x005BF900(stream)                                (__thiscall, no stack args: skip to the next record; result ignored (overwritten below))
// return 0x005BBFA0(ECX = *(this + 0x8), 0x400, 0x200FF)       (__thiscall, RET 8; the object pointer is RE-READ from this+0x8 AFTER all the calls above; its EAX stays in EAX at the RET)
//
// EAX AT THE RET: the result of 0x005BBFA0. Every path of 0x005BBFA0 reaches `mov eax,edi` (0x005BBFFB) before any `ret` (the early `jz` jumps all land at or before it), i.e. it always
// writes the whole of EAX itself and never hands back the caller's EAX: a plain call is enough, no preload thunk.
// Verified in the function lab (tests/lab/ZMaterialDesc_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMaterialDesc_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t* const o = static_cast<uint8_t*>(self);
    h2::callThis<void>(0x0047E340, self, stream);
    h2::callThis<uint32_t>(0x005C0240, stream, o + 0x18, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, o + 0x1C, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, o + 0x20, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, o + 0x3C, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, o + 0x30, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, o + 0x38, 1u);
    h2::callThis<uint32_t>(0x005C0460, stream, o + 0x34, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, o + 0x24, 1u);
    const uint32_t r = h2::callThis<uint32_t>(0x005BF8E0, stream);
    if ((r & 0xFFu) == 8u) {
        h2::callThis<uint32_t>(0x005C0240, stream, o + 0x28, 1u);
        h2::callThis<uint32_t>(0x005C0240, stream, o + 0x2C, 1u);
    }
    h2::callThis<uint32_t>(0x005BF900, stream);
    return h2::callThis<uint32_t>(0x005BBFA0, rdp(self, 0x8), 0x400u, 0x200FFu);
}

} // namespace h2::impl
