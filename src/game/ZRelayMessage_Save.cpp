// ZRelayMessage_Save -- 0x004A1370 -- vtable method of ZRelayMessage: clear flag 0x40, then write the word at +0x72, the word at +0x74 and the dword at +0x76 to a stream. Returns true.
//
//   uint32_t __thiscall ZRelayMessage_Save(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the last stream call (see below)
//
//   dword[this+8] &= 0xFFFFFFBF;                                       // `and [esi+8],0xFFFFFFBF`
//   stream->operator<<((uint32_t)word[this+0x72]);                     // 0x0042BD80 (__thiscall, one stack argument = the VALUE, RET 4; writes 2 bytes through vf4)
//   stream->operator<<((uint32_t)word[this+0x74]);                     // the second field is read AFTER the first call
//   r = stream->operator<<(dword[this+0x76]);                          // 0x0042BDC0 (same shape; writes 4 bytes)
//   return (r & 0xFFFFFF00) | 1;                                       // `mov al,1` after the last call: only AL is written
//
// Callee-EAX: 0x0042BDC0 ends `mov eax,esi ; pop esi ; ret 4` on its only path (EAX = the stream pointer in full), so a plain call is exact.
// Convention: vtable data slot only (0x0064D1C8), asm-derived (`mov esi,ecx`, `mov edi,[esp+0xc]` after two pushes = the first stack argument, `ret 4`).
// Verified in the function lab (tests/lab/ZRelayMessage_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZRelayMessage_Save(void* self, void* /*edx*/, void* stream) {
    wr<uint32_t>(self, 8, rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(rd<uint16_t>(self, 0x72)));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(rd<uint16_t>(self, 0x74)));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x76));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
