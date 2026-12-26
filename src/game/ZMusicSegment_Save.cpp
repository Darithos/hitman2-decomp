// ZMusicSegment_Save -- 0x004A9B70 -- (soundcontrol.cpp; vtable-only, Save slot, data reference at 0x0064D8B8) write the music segment to a save stream: clear flag bit 0x40, then write the
// fields in file order.
//
//   uint32_t __thiscall ZMusicSegment_Save(void* this, void* stream);   // RET 4; EAX = (result of the last 0x0042BDC0 call & 0xFFFFFF00) | 1 (the original ends `mov al,1`)
//
//   [this+8] &= 0xFFFFFFBF;
//   I(v) = 0x0042BDC0(stream, v)   ZSaveGame::operator<<(int):  __thiscall, ONE stack arg = the VALUE, RET 4, returns the stream in all of EAX (`mov eax,esi`)
//   B(v) = 0x0042BE00(stream, v)   ZSaveGame::operator<<(byte): __thiscall, ONE stack arg = the value (the byte at this+0x82 zero-extended: `xor ecx,ecx ; mov cl,[esi+0x82]`), RET 4
//   I([this+0x72]); I([this+0x76]); I([this+0x7A]); I([this+0x7E]); B([this+0x82]); I([this+0x83]); I([this+0x87]); I([this+0x8B]);
//   return (r & 0xFFFFFF00) | 1;      // r = the result of the last call
//
// Each value is read right before its own call (a mock may change memory). All callee EAX writes are full, so the plain call result is exact.
// Verified in the function lab (tests/lab/ZMusicSegment_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMusicSegment_Save(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x72));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x76));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x7A));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x7E));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x82)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x83));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x87));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x8B));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
