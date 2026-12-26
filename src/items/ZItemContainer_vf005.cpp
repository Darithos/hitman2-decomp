// ZItemContainer vtable slot 5 -- 0x00479320 -- serialise-style method: base-class part first, then two fields of the container streamed into `stream`.
//
//   uint32_t __thiscall ZItemContainer_vf005(ZItemContainer* this, void* stream);   // RET 4; EAX = (result of the last call 0x0042BE00 with its low byte forced to 1)
//
//   0x004735F0(this, stream);                              // thiscall, 1 stack arg
//   0x0042BFF0(stream, this->dword[+0x88]);                // thiscall on the stream object, field re-read AFTER the call above
//   r = 0x0042BE00(stream, (uint32_t)this->byte[+0x8C]);   // the byte is zero-extended (xor ecx,ecx; mov cl,[esi+0x8c]); re-read after the call above
//   return (r & 0xFFFFFF00) | 1;                           // the original ends in `mov al,1`: bits 8..31 of EAX are what the last call left there
//
// EAX: only AL is written by the original (`MOV AL,1`), the upper 24 bits are the upper 24 bits of the 0x0042BE00 result; reproduced exactly.
// Verified in the function lab (tests/lab/ZItemContainer_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemContainer_vf005(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x004735F0, self, stream);
    h2::callThis<uint32_t>(0x0042BFF0, stream, rd<uint32_t>(self, 0x88));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x8C)));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
