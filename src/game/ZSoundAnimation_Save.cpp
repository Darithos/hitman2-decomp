// ZSoundAnimation_Save -- 0x004A7470 -- ZSoundAnimation::Save (soundcontrol.cpp): clears flag 0x40 of this+0x8 and writes four fields to the save stream.
//
//   uint32_t __thiscall ZSoundAnimation_Save(ZSoundAnimation* this, ZSaveGame* stream);        // RET 4 (vtable 0x0064D688 slot 2)
//
//   this[0x08] &= ~0x40;
//   0x0042BD80(stream, (uint16)this[0x72]);   // operator<<(word): __thiscall, ECX = stream, one stack argument (RET 4); `xor eax,eax ; mov ax,[esi+0x72]` = zero-extended word
//   0x0042BDC0(stream, this[0x74]);           // operator<<(dword): same convention
//   0x0042BDC0(stream, this[0x7C]);
//   0x0042BDC0(stream, this[0x80]);
//   return (r & 0xFFFFFF00) | 1;              // `mov al,1`: EAX = the result of the LAST call (operator<< returns the stream: `mov eax,esi`, written on every path) with AL = 1
// The callees write the whole EAX on every path (`mov eax,esi` before RET 4), so no preload thunk is needed; the lab mock returns random values so the upper bits are compared.
// Callers: none direct (vtable slot only). Verified in the function lab (tests/lab/ZSoundAnimation_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSoundAnimation_Save(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 0x08, h2::rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    const uint32_t w = h2::rd<uint16_t>(self, 0x72);
    h2::callThis<uint32_t>(0x0042BD80, stream, w);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x74));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x7C));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x80));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
