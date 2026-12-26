// ZViewNotify_Save -- 0x004B00B0 -- (vtable slot at 0x0064E638, no direct caller) clear bit 6 of the flag dword at this+8 and write two words of the view-notify object to the save stream.
//
//   uint32_t __thiscall ZViewNotify_Save(void* this, void* stream);   // RET 4; EAX = (r2 & 0xFFFFFF00) | 1, r2 = the result of the second stream call (`mov al,1` writes only AL)
//
//   [this+8] &= ~0x40;
//   r1 = 0x0042BD80(stream, (uint16_t)[this+0x7A]);   // ZSaveGame::operator<<(short): __thiscall, ONE stack argument (RET 4; it pushes the zero-extended word), returns the stream (`mov eax,esi`)
//   r2 = 0x0042BD80(stream, (uint16_t)[this+0x7C]);   // `mov ecx,edi`: the receiver is the original stream again (not the previous result); [this+0x7C] is read AFTER the first call
//   return (r2 & 0xFFFFFF00) | 1;
//
// `xor eax,eax ; mov ax,[esi+0x7A]` / `xor ecx,ecx ; mov cx,[esi+0x7C]` zero-extend the words into the pushed argument. 0x0042BD80 writes EAX on its single path, so r2 can be
// used directly (no preload thunk); the first result is dead. No direct caller (vtable slot only): the convention comes from the asm (`mov edi,[esp+0xc]` after two pushes = the first stack argument, `ret 4`).
// Verified in the function lab (tests/lab/ZViewNotify_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZViewNotify_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t a = h2::rd<uint16_t>(self, 0x7A);
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BD80, stream, a);
    const uint32_t b = h2::rd<uint16_t>(self, 0x7C);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BD80, stream, b);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
