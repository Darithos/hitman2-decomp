
// CCHECKOBJINOBJ_Init -- 0x004C5620 -- cameracontrol.cpp: loads the object from a script/stream. this+0x72 = 0; this+0x73 = GeomPtrToRef(this+0x6E) (0x00424310 on g_pSysInterface->0x98,
// thiscall, 1 stack argument, RET 4); then from the stream object a2 (the SECOND stack argument, `mov edi,[esp+0x10]` after two pushes and a call: ECX of each call): this+0x7B = 0x005C1430(stream), this+0x83 = 0x005C1430(stream), this+0x7F = 0x005C1430(stream),
// word this+0x77 = (word) 0x005C1530(stream), word this+0x79 = (word) 0x005C1530(stream) (thiscall, no stack argument, plain RET: a dword reader and a word reader of a tagged-value stream).
//
//   uint32_t __thiscall CCHECKOBJINOBJ_Init(void* this, uint32_t a1, void* stream);   // RET 8; a1 is never read
//   EAX AT THE RET: the result of the last 0x005C1530 call, in full (the `mov word ptr [esi+0x79],ax` only stores its low half).
//
// Callee-EAX: 0x005C1430 / 0x005C1530 start with `xor eax,eax` and write EAX on every path (the word reader ends `mov ax,dx` after EAX was loaded from its own data), so none returns
// the caller's EAX: plain calls. Global: g_pSysInterface 0x006A8C64 read once, unchecked.
// Verified in the function lab (tests/lab/CCHECKOBJINOBJ_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCHECKOBJINOBJ_Init(void* self, void* /*edx*/, uint32_t /*a1*/, void* stream) {
    const uint32_t ptrIn = h2::rd<uint32_t>(self, 0x6E);
    h2::wr<uint8_t>(self, 0x72, 0);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), ptrIn);
    h2::wr<uint32_t>(self, 0x73, ref);
    h2::wr<uint32_t>(self, 0x7B, h2::callThis<uint32_t>(0x005C1430, stream));
    h2::wr<uint32_t>(self, 0x83, h2::callThis<uint32_t>(0x005C1430, stream));
    h2::wr<uint32_t>(self, 0x7F, h2::callThis<uint32_t>(0x005C1430, stream));
    const uint32_t w1 = h2::callThis<uint32_t>(0x005C1530, stream);
    h2::wr<uint16_t>(self, 0x77, static_cast<uint16_t>(w1));
    const uint32_t w2 = h2::callThis<uint32_t>(0x005C1530, stream);
    h2::wr<uint16_t>(self, 0x79, static_cast<uint16_t>(w2));
    return w2;
}

} // namespace h2::impl
