// ZSelectNotify_Save -- 0x004A1CE0 -- save the ZSelectNotify: clear flag bit 6 of this->0x08 and stream five fields (dword +0x72, word +0x76, dword +0x78, word +0x7C, dword +0x7E)
// into the save stream with the operator<< helpers 0x0042BDC0 (dword) and 0x0042BD80 (word, zero-extended to a dword argument).
//
//   uint32_t __thiscall ZSelectNotify_Save(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the last call (0x0042BDC0)
//
//   [this+8] &= 0xFFFFFFBF;
//   0x0042BDC0(stream, dword [this+0x72]); 0x0042BD80(stream, word [this+0x76]); 0x0042BDC0(stream, dword [this+0x78]);
//   0x0042BD80(stream, word [this+0x7C]); r = 0x0042BDC0(stream, dword [this+0x7E]);   // each __thiscall, ECX = stream, one stack argument, RET 4
//   return (r & 0xFFFFFF00) | 1;     // `mov al,1`: only AL is written after the last call
//
// Callee-EAX: 0x0042BDC0 / 0x0042BD80 both end `mov eax,esi` (esi = ECX = the stream) after their virtual call, so they write all of EAX on their single path: plain calls are enough.
// No direct caller found in the dump (vtable slot). Verified in the function lab (tests/lab/ZSelectNotify_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSelectNotify_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x72));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x76)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x78));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x7C)));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x7E));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
