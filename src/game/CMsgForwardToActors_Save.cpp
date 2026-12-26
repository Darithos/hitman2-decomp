// CMsgForwardToActors_Save -- 0x00488830 -- serialises four fields of a message-forward object (action.cpp) into the stream object passed as argument.
//
//   uint32_t __thiscall CMsgForwardToActors_Save(void* this, void* stream);   // RET 4
//
// this->flags (+0x08) &= ~0x40;
// 0x0042BD80(stream, (uint16)this->+0x72);  0x0042BD80(stream, (uint16)this->+0x74);   // __thiscall, 1 stack arg, RET 4: write a word through stream vf4
// 0x0042BDC0(stream, this->+0x76);          0x0042BDC0(stream, this->+0x7A);          // __thiscall, 1 stack arg, RET 4: write a dword
// EAX = (result of the last call & 0xFFFFFF00) | 1   (`mov al,1`; both callees end in `mov eax,esi`, i.e. return their ECX = stream, written in full on their single path)
// Verified in tests/lab/CMsgForwardToActors_Save.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CMsgForwardToActors_Save(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 0x08, h2::rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    const uint32_t w0 = h2::rd<uint16_t>(self, 0x72);
    h2::callThis<uint32_t>(0x0042BD80, stream, w0);
    const uint32_t w1 = h2::rd<uint16_t>(self, 0x74);
    h2::callThis<uint32_t>(0x0042BD80, stream, w1);
    const uint32_t d0 = h2::rd<uint32_t>(self, 0x76);
    h2::callThis<uint32_t>(0x0042BDC0, stream, d0);
    const uint32_t d1 = h2::rd<uint32_t>(self, 0x7A);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, d1);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
