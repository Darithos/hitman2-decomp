// CMsgForward_Load -- 0x004880A0 -- load the CMsgForward: clear flag bit 6 of this->0x08, then read the dword at this+0x72 and the word at this+0x76 from the stream.
// Referenced only from the vtable slot at 0x0064B884 (no direct caller).
//
//   uint32_t __thiscall CMsgForward_Load(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of 0x0042BDA0 (see below)
//
//   [this+8] &= 0xFFFFFFBF;                                   // `mov edx,[esi+8] ; ... and edx,0xffffffbf ; ... mov [esi+8],edx`
//   0x0042BDE0(stream /*ECX*/, this + 0x72);                  // operator>>(dword*): __thiscall, one stack argument (the ADDRESS), RET 4; result dead
//   r = 0x0042BDA0(stream /*ECX*/, this + 0x76);              // operator>>(word*): __thiscall, one stack argument (the ADDRESS), RET 4
//   return (r & 0xFFFFFF00) | 1;                              // `mov al,1`: only AL is written after the call, bits 8..31 are the callee's EAX
//
// Callee-EAX: 0x0042BDA0 ends `mov eax,esi` (the stream pointer, ESI = ECX) after its virtual call, so it writes all of EAX on its single path: a plain call is enough (no preload thunk).
// Verified in the function lab (tests/lab/CMsgForward_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CMsgForward_Load(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0x72);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDA0, stream, static_cast<uint8_t*>(self) + 0x76);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
