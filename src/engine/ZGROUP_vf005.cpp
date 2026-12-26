// ZGROUP::vf005 -- 0x0043F0B0 -- write the group to a stream: the base part first, then eight fields of this object.
//
//   uint32_t __thiscall ZGROUP_vf005(ZGROUP* this, Stream* stream);                    // RET 4; EAX see below
//
// r = 0x0043BBF0(this, stream)               (__thiscall, 1 stack arg: the base class write)
// if (AL(r) == 0) return r;                  (EAX = the callee's full result, its low byte is 0)
// Stream methods (__thiscall on the stream, 1 stack arg each, results ignored except the last):
//   0x0042BE80(stream, this+0x18)   0x0042BE80(stream, this+0x24)                                        (12-byte blocks: the pointers are passed)
//   0x0042BDC0(stream, [this+0x30])  [this+0x34]  [this+0x38]  [this+0x3C]  [this+0x40]  [this+0x58]    (one dword each, read just before each call)
// return (<result of the last 0x0042BDC0 call> & 0xFFFFFF00) | 1;     (`mov al, 1`: only AL is written, bits 8..31 stay what the last callee left)
//
// Verified in the function lab (tests/lab/ZGROUP_vf005.cpp), full EAX compared on both paths. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGROUP_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043BBF0, self, stream);
    if ((r & 0xFFu) == 0) return r;
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0042BE80, stream, p + 0x18);
    h2::callThis<uint32_t>(0x0042BE80, stream, p + 0x24);
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x30));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x34));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x38));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x3C));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x40));
    const uint32_t last = h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x58));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
