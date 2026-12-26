// ZCONTROL vtable slot 6 -- 0x004BF1F0 -- load-game: let the base class read its state, then read this control's fields from the stream.
//
//   uint32_t __thiscall ZCONTROL_vf006(ZCONTROL* this, ZLoadGame* stream);       // RET 4; callers read AL (the ok flag); the upper EAX bits are the stream's, see below
//
// r = 0x0043F130(this, stream)           (__thiscall: ECX = this; RET 4; the base-class vf006; only AL is tested)
// if (AL(r) == 0) return r;              EAX = the callee's whole EAX, untouched (upper bits included; for the real callee AL is never 0, the path is
//                                        only reachable with a mock)
// then, in this order, 0x0042BDE0(stream, int* p) ("stream >> int", __thiscall, RET 4, returns the stream in EAX; reads 4 bytes into *p) with
// p = this+0x60, 0x64, 0x68, 0x6C, 0x70, 0x78, 0x7C, 0x80, 0x84; 0x0042BE20(stream, bool* p) (reads 1 byte) with p = this+0x88 and this+0x8B;
// 0x0042BDE0 again with p = this+0x8C, 0x90, 0x94, 0x98, 0x9C, 0xA0 and finally this+0x74.
// EAX at the success RET = `mov al,1` on top of the result of the LAST call (0x0042BDE0 for this+0x74): (r_last & 0xFFFFFF00) | 1 (really: the stream
// pointer with its low byte replaced by 1). It is NOT a clean 0/1.
// Verified in the function lab (tests/lab/ZCONTROL_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCONTROL_vf006(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    const uint32_t r = h2::callThis<uint32_t>(0x0043F130, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x60);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x64);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x68);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x6C);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x70);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x78);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x7C);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x80);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x84);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x88);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x8B);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x8C);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x90);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x94);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x98);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x9C);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0xA0);
    const uint32_t last = h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x74);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
