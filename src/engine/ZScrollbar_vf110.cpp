// ZScrollbar::vf110 (load from a property stream) -- 0x004BFDA0 -- read the ZCONTROL base properties, then three ints from the stream, and set this+0xA4 = (first int == 0).
//
//   uint32_t __thiscall ZScrollbar_vf110(ZScrollbar* this, void* stream);          // RET 4; EAX = 1 if the first int read was 0, else 0 (also stored at this+0xA4)
//
// 0x004BEFD0(this, stream)                    (__thiscall, RET 4: the ZCONTROL base read; result ignored)
// v = (int)stream;  0x005C0240(stream, &v, 1)  (__thiscall on the stream, RET 8: read 1 int into v; result ignored. `v` is the function's own ARGUMENT SLOT: the original passes the address of
//                                               its incoming stack argument, so if the reader writes nothing, v still holds the stream pointer)
// 0x005C0460(stream, this + 0xC0, 1)          (same reader, read 1 int into this+0xC0)
// 0x005C0240(stream, this + 0xB0, 1)          (read 1 int into this+0xB0)
// 0x005BF900(stream)                          (__thiscall, no stack args; skips one record; result ignored: EAX is overwritten by the XOR below)
// this->0xA4 = (v == 0);   return (v == 0);   // `xor eax,eax ; test ecx,ecx ; setz al`: the whole of EAX is 0 or 1; v is re-read from the argument slot AFTER the 0x005BF900 call
// (0x005C0240 is a 5-byte `jmp 0x005C0460` stub in the exe; both are called by address as the original does.) The reader writes exactly one dword per int (4 * count bytes).
// Verified in the function lab (tests/lab/ZScrollbar_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZScrollbar_vf110(void* self, void* /*edx*/, void* stream) {
    int32_t v = static_cast<int32_t>(reinterpret_cast<uintptr_t>(stream));        // the argument slot the original hands to the reader
    h2::callThis<uint32_t>(0x004BEFD0, self, stream);
    h2::callThis<uint32_t>(0x005C0240, stream, &v, 1u);
    h2::callThis<uint32_t>(0x005C0460, stream, static_cast<uint8_t*>(self) + 0xC0, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, static_cast<uint8_t*>(self) + 0xB0, 1u);
    h2::callThis<uint32_t>(0x005BF900, stream);
    const uint32_t r = (v == 0) ? 1u : 0u;
    wr<uint32_t>(self, 0xA4, r);
    return r;
}

} // namespace h2::impl
