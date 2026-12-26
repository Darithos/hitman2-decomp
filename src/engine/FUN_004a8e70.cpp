// FUN_004a8e70 -- 0x004A8E70 -- (soundcontrol.cpp) save an object of the soundcontrol family to a stream: clear flag bit 6 of this->0x08, then write two words, two bytes and seven dwords
// through the stream's helpers 0x0042BD80 (word), 0x0042BE00 (byte) and 0x0042BDC0 (dword); each helper takes the VALUE on the stack (it passes the address of its own argument on).
// Referenced only from vtable slots (0x0064D7A8 and 0x0064D830: slot 2 of two class vtables), no direct caller. Mirror of FUN_004a8dd0 (the Load).
//
//   uint32_t __thiscall FUN_004a8e70(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the LAST helper call (0x0042BDC0 with [this+0x90])
//
//   [this+8] &= 0xFFFFFFBF;
//   0x0042BD80(stream, word [this+0x72]); 0x0042BD80(stream, word [this+0x74]);             // __thiscall, ECX = stream, one stack argument (zero-extended), RET 4
//   0x0042BE00(stream, byte [this+0x76]); 0x0042BE00(stream, byte [this+0x77]);
//   0x0042BDC0(stream, dword [this+0x78 / 0x7C / 0x80 / 0x84 / 0x88 / 0x8C / 0x90]);
//
// Callee-EAX: all three helpers write all of EAX on their single path (`mov eax,esi`, `ret 4`): a plain call is enough; the original ends in `mov al,1`. Each field is read right before its call.
// Verified in the function lab (tests/lab/FUN_004a8e70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004a8e70(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x72)));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x74)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x76)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x77)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x78));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x7C));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x80));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x84));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x88));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x8C));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x90));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
