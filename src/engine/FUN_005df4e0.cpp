// FUN_005df4e0 -- 0x005DF4E0 -- write a record to the stream argument: [this] as a dword (stream vf11), the 12 bytes at this+4 (stream vf16 with the address), then the two sub-objects at this+0x10 and this+0x2C through 0x005EA430.
//
//   uint32_t __thiscall FUN_005df4e0(void* this, ZStream* stream);        // RET 4; EAX = the result of the LAST call (0x005EA430 on this+0x2C)
//
//   stream.vf11([this+0]);                    // call [vt+0x2C], one stack argument, ECX = stream, result ignored   (slot = 0x2C/4 = 11; the receiver's own vtable, start not known: argument pointer)
//   stream.vf16(this + 4);                    // call [vt+0x40], one stack argument, ECX = stream, result ignored   (slot 16)
//   0x005EA430(this + 0x10, stream, 0);       // __thiscall, RET 8 (two arguments: stream, 0), ECX = this+0x10
//   return 0x005EA430(this + 0x2C, stream, 0);
//
// Callee-EAX: 0x005EA430 ends `mov eax,[edi+8]` / the zero-count path with EAX = 0: it writes all of EAX on every path (read in 0x005EA430.asm), so the last call is a plain call.
// Verified in the function lab (tests/lab/FUN_005df4e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

uint32_t __fastcall FUN_005df4e0(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::vcall<uint32_t>(stream, 11, rd<uint32_t>(p, 0));
    h2::vcall<uint32_t>(stream, 16, p + 4);
    h2::callThis<uint32_t>(0x005EA430, p + 0x10, stream, 0u);
    return h2::callThis<uint32_t>(0x005EA430, p + 0x2C, stream, 0u);
}

} // namespace h2::impl
