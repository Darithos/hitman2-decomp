// ZCONTROL vtable slot 5 -- 0x004BF0E0 -- save-game: let the base class write its state, then write this control's fields to the stream.
//
//   uint32_t __thiscall ZCONTROL_vf005(ZCONTROL* this, ZSaveGame* stream);       // RET 4; callers read AL (the ok flag); the upper EAX bits are the stream's, see below
//
// r = 0x0043F0B0(this, stream)           (__thiscall: ECX = this; RET 4; the base-class vf005; only AL is tested)
// if (AL(r) == 0) return r;              EAX = the callee's whole EAX, untouched (upper bits included; for the real callee AL is never 0, the path is
//                                        only reachable with a mock)
// then, in this order, 0x0042BDC0(stream, <dword>) ("stream << int", __thiscall, RET 4, returns the stream in EAX) for the dwords this+0x60, 0x64, 0x68,
// 0x6C, 0x70, 0x78, 0x7C, 0x80, 0x84; 0x0042BE00(stream, <byte>) ("stream << bool", the byte zero-extended to a dword) for this+0x88 and this+0x8B;
// 0x0042BDC0 again for this+0x8C, 0x90, 0x94, 0x98, 0x9C, 0xA0 and finally this+0x74. Every field is read from memory immediately before ITS call.
// EAX at the success RET = `mov al,1` on top of the result of the LAST call (0x0042BDC0 for this+0x74): (r_last & 0xFFFFFF00) | 1 (really: the stream
// pointer with its low byte replaced by 1). It is NOT a clean 0/1.
// Verified in the function lab (tests/lab/ZCONTROL_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCONTROL_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043F0B0, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x60));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x64));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x68));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x6C));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x70));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x78));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x7C));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x80));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x84));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x88)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x8B)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x8C));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x90));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x94));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x98));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x9C));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0xA0));
    const uint32_t last = h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x74));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
