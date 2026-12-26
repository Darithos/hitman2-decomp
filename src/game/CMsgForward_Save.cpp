// CMsgForward_Save -- 0x00488060 -- save the CMsgForward: clear flag bit 6 of this->0x08, then stream the dword at this+0x72 and the word at this+0x76 into the save stream.
// Referenced only from the vtable slot at 0x0064B880 (no direct caller).
//
//   uint32_t __thiscall CMsgForward_Save(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of 0x0042BD80 (see below)
//
//   a = [this+0x72];  [this+8] &= 0xFFFFFFBF;                // `mov edx,[esi+8] ; mov eax,[esi+0x72] ; ... and edx,0xffffffbf ; mov [esi+8],edx` (both reads before the store)
//   0x0042BDC0(stream /*ECX*/, a);                           // operator<<(dword): __thiscall, one stack argument, RET 4; result dead
//   w = word [this+0x76] (zero-extended: `xor ecx,ecx ; mov cx,[esi+0x76]`, read AFTER the first call)
//   r = 0x0042BD80(stream /*ECX*/, w);                       // operator<<(word): __thiscall, one stack argument (the zero-extended value), RET 4
//   return (r & 0xFFFFFF00) | 1;                             // `mov al,1`: only AL is written after the call, bits 8..31 are the callee's EAX
//
// Callee-EAX: 0x0042BD80 ends `mov eax,esi` (the stream pointer, ESI = ECX) after its virtual call, so it writes all of EAX on its single path: a plain call is enough (no preload thunk).
// Verified in the function lab (tests/lab/CMsgForward_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CMsgForward_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    const uint32_t value = h2::rd<uint32_t>(self, 0x72);
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDC0, stream, value);
    const uint32_t word = h2::rd<uint16_t>(self, 0x76);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BD80, stream, word);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
