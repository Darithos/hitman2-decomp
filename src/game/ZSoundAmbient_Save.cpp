// ZSoundAmbient_Save -- 0x004AA8F0 -- (soundcontrol.cpp) save the ambient-sound control to a stream: clear flag bit 6 of this->0x08, then write two words, three dwords and four bytes
// through the stream's helpers 0x0042BD80 (word), 0x0042BDC0 (dword) and 0x0042BE00 (byte); each helper takes the VALUE on the stack. Mirror of ZSoundAmbient_Load (0x004AA7B0).
// Referenced only from the vtable slot at 0x0064DA60 (ZSoundAmbient vtable stored at 0x0064DA58; slot 2), no direct caller.
//
//   uint32_t __thiscall ZSoundAmbient_Save(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the LAST helper call (0x0042BE00 with [this+0x1F5])
//
//   [this+8] &= 0xFFFFFFBF  (the original reads [this+8] before the first word field, stores it right after);
//   0x0042BD80(stream, word [this+0x82]); 0x0042BD80(stream, word [this+0x84]);
//   0x0042BDC0(stream, dword [this+0x1DE / 0x1E2 / 0x1E6]);
//   0x0042BE00(stream, byte [this+0x1F2 / 0x1F3 / 0x1F4 / 0x1F5]);
//
// Callee-EAX: all three helpers write all of EAX on their single path (`mov eax,esi`, `ret 4`): a plain call is enough; the original ends in `mov al,1`.
// (The dword argument of the first 0x0042BDC0 call is built as `push ecx ; mov eax,esp ; mov [eax],edx`: one pushed dword = the field value.)
// Verified in the function lab (tests/lab/ZSoundAmbient_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSoundAmbient_Save(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x82)));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x84)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x1DE));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x1E2));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x1E6));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x1F2)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x1F3)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x1F4)));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x1F5)));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
