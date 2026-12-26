// ZAllocMany vtable slot 5 -- 0x00460220 -- save: write the ZGROUP part (0x0043F0B0), then a flag byte, a word and the allocation tables of this object to the stream.
//
//   uint32_t __thiscall ZAllocMany_vf005(ZAllocMany* this, ZSaveGame* stream);       // RET 4; EAX see below
//
// r = 0x0043F0B0(this, stream)                (__thiscall, 1 stack arg: the base class write)
// if (AL(r) == 0) return r;                   (EAX = the callee's full result, its low byte is 0)
// stream methods (__thiscall on the stream, 1 stack arg each):
//   0x0042BE00(stream, (uint32_t)byte [this+0x72])        the byte is zero-extended into the pushed dword
//   0x0042BD80(stream, (uint32_t)word [this+0x70])        the word is zero-extended
//   if (byte [this+0x72] != 0)                            (the byte is read AGAIN after the two calls)
//       r = 0x0042C0B0(stream, [this+0x6C]);  return (r & 0xFFFFFF00) | 1;
//   else
//       0x0042BDC0(stream, [this+0x5C]);  0x0042BDC0(stream, [this+0x60]);
//       stream->vf4([this+0x64], [this+0x5C] << 2);       (virtual call, slot 4 = vtable offset 0x10, 2 stack args: buffer pointer, byte count)
//       r = stream->vf4([this+0x68], [this+0x60] << 2);   return (r & 0xFFFFFF00) | 1;
//
// EAX AT THE RET: `mov al,1` writes only AL, so bits 8..31 are the last callee's result: 0x0042C0B0 ends with `mov eax,esi` (the stream pointer); the stream is a
// ZSaveGame whose slot 4 (0x0042AE50 -> 0x0042AAD0) ends `mov eax,edx` (data\callee_eax_waivers.json: "ZSaveGame_Add"), so both write EAX in full and a plain call is exact.
// The early path returns the 0x0043F0B0 result unchanged (that callee always ends with the result of 0x0043BBF0 / `mov al,1`, in full EAX).
// Fields of `this` are read at the moments the original reads them (the byte at +0x72 twice, the others right before each call).
// Verified in the function lab (tests/lab/ZAllocMany_vf005.cpp), full EAX compared on every path. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZAllocMany_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t base = h2::callThis<uint32_t>(0x0043F0B0, self, stream);
    if ((base & 0xFFu) == 0) return base;
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x72)));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(rd<uint16_t>(self, 0x70)));
    if (rd<uint8_t>(self, 0x72) != 0) {
        const uint32_t r = h2::callThis<uint32_t>(0x0042C0B0, stream, rd<uint32_t>(self, 0x6C));
        return (r & 0xFFFFFF00u) | 1u;
    }
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x5C));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x60));
    {
        const uint32_t bytes = rd<uint32_t>(self, 0x5C) << 2;
        const uint32_t buf = rd<uint32_t>(self, 0x64);
        h2::vcall<uint32_t>(stream, 4, buf, bytes);
    }
    const uint32_t bytes = rd<uint32_t>(self, 0x60) << 2;
    const uint32_t buf = rd<uint32_t>(self, 0x68);
    const uint32_t r = h2::vcall<uint32_t>(stream, 4, buf, bytes);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
