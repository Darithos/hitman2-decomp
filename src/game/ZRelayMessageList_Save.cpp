// ZRelayMessageList_Save -- 0x004A1750 -- save the ZRelayMessageList: clear flag bit 6 of this->0x08 and stream four fields into the save stream with the operator<< helpers
// 0x0042BDC0 (dword) and 0x0042BD80 (word, zero-extended to a dword argument) and 0x0042BFF0 (value argument).
//
//   uint32_t __thiscall ZRelayMessageList_Save(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the last call (0x0042BFF0)
//
//   v = dword [this+0x7E]; [this+8] &= 0xFFFFFFBF;
//   0x0042BDC0(stream, v); 0x0042BD80(stream, word [this+0x72]); 0x0042BD80(stream, word [this+0x74]); r = 0x0042BFF0(stream, dword [this+0x76]);
//   (each __thiscall, ECX = stream, one stack argument, RET 4; the last one receives the VALUE of the dword at this+0x76, `mov ecx,[esi+0x76] ; push ecx`)
//   return (r & 0xFFFFFF00) | 1;     // `mov al,1`: only AL is written after the last call
//
// Callee-EAX: 0x0042BDC0 / 0x0042BD80 / 0x0042BFF0 all end `mov eax,esi` (the stream) after their virtual call: they write all of EAX on their single path, plain calls are enough.
// No direct caller found in the dump (vtable slot). Verified in the function lab (tests/lab/ZRelayMessageList_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZRelayMessageList_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    const uint32_t v = h2::rd<uint32_t>(self, 0x7E);
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDC0, stream, v);
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x72)));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x74)));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BFF0, stream, h2::rd<uint32_t>(self, 0x76));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
