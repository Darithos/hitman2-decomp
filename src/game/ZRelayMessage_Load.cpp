// ZRelayMessage_Load -- 0x004A13B0 -- vtable method of ZRelayMessage: clear flag 0x40, then read the word at +0x72, the word at +0x74 and the dword at +0x76 from a stream. Returns true.
//
//   uint32_t __thiscall ZRelayMessage_Load(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the last stream call (see below)
//
//   dword[this+8] &= 0xFFFFFFBF;                                   // read-modify-write, stored BEFORE the stream calls
//   stream->operator>>(this+0x72);   stream->operator>>(this+0x74);   // 0x0042BDA0 (__thiscall, one stack argument = the destination pointer, RET 4; reads 2 bytes via vf6 of the stream)
//   r = stream->operator>>(this+0x76);                               // 0x0042BDE0 (same shape; reads 4 bytes)
//   return (r & 0xFFFFFF00) | 1;                                     // `mov al,1` after the last call: only AL is written, EAX bits 8..31 stay as 0x0042BDE0 left them
//
// Callee-EAX: 0x0042BDE0 ends `mov eax,esi ; pop esi ; ret 4` on its only path (EAX = the stream pointer, written in full), 0x0042BDA0 likewise: so the bits 8..31 are the stream pointer's
// and a plain call is exact. Convention: vtable data slot only (0x0064D1CC), asm-derived (`mov esi,ecx`, `mov edi,[esp+0xc]` after two pushes = the first stack argument, `ret 4`).
// Verified in the function lab (tests/lab/ZRelayMessage_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZRelayMessage_Load(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    wr<uint32_t>(self, 8, rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDA0, stream, p + 0x72);
    h2::callThis<uint32_t>(0x0042BDA0, stream, p + 0x74);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x76);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
