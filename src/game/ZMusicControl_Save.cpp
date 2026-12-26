// ZMusicControl_Save -- 0x004AA0C0 -- (soundcontrol.cpp) save the music control to a stream: clear flag bit 6 of this->0x08, then write two bytes, three dwords and four words through the
// stream's helpers 0x0042BE00 (byte), 0x0042BDC0 (dword) and 0x0042BD80 (word); each helper takes the VALUE on the stack. Mirror of ZMusicControl_Load (0x004AA010).
// Referenced only from the vtable slot at 0x0064D940 (ZMusicControl vtable stored at 0x0064D938; slot 2), no direct caller.
//
//   uint32_t __thiscall ZMusicControl_Save(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the LAST helper call (0x0042BD80 with word [this+0x1E1])
//
//   [this+8] &= 0xFFFFFFBF  (the original reads [this+8] first, stores it after the first field read);
//   0x0042BE00(stream, byte [this+0x1E3]); 0x0042BE00(stream, byte [this+0x1E4]);
//   0x0042BDC0(stream, dword [this+0x1F1 / 0x1F5 / 0x1F9]);
//   0x0042BD80(stream, word [this+0x1DB / 0x1DD / 0x1DF / 0x1E1]);
//
// Callee-EAX: all three helpers write all of EAX on their single path (`mov eax,esi`, `ret 4`): a plain call is enough; the original ends in `mov al,1`.
// (The dword argument of the first 0x0042BDC0 call is built as `push ecx ; mov eax,esp ; mov [eax],edx`: one pushed dword = the field value.)
// Verified in the function lab (tests/lab/ZMusicControl_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMusicControl_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    const uint32_t b0 = h2::rd<uint8_t>(self, 0x1E3);
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BE00, stream, b0);
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x1E4)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x1F1));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x1F5));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x1F9));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x1DB)));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x1DD)));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x1DF)));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x1E1)));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
