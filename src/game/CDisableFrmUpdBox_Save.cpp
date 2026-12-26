// CDisableFrmUpdBox_Save -- 0x005031F0 -- CDisableFrmUpdBox::Save(stream) (vtable data reference 0x00656A58, slot 2): clear flag bit 6 (0x40) in the dword this+8, write the byte this+0x7F to
// the stream and return 1 in AL.
//
//   uint32_t __thiscall CDisableFrmUpdBox_Save(void* this, void* stream);   // RET 4; EAX = (0x0042BE00's EAX & 0xFFFFFF00) | 1  (`mov al,1`: only AL is written)
//
//   flags = this->dword[8];  b = this->byte[0x7F];  this->dword[8] = flags & ~0x40;
//   r = 0x0042BE00(stream, b);                    // ZSaveGame_op6_0042BE00: __thiscall on the STREAM, one stack argument = the byte zero-extended (RET 4); returns its ECX (the stream)
//   return (r & 0xFFFFFF00) | 1;
//
// Callee-EAX: 0x0042BE00 ends `mov eax,esi` (esi = its ECX) on its only path: all of EAX, no preload needed. No `entryEax`: the original never reads EAX before writing it.
// Verified in the function lab (tests/lab/CDisableFrmUpdBox_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CDisableFrmUpdBox_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    const uint32_t b = h2::rd<uint8_t>(self, 0x7F);
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BE00, stream, b);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
