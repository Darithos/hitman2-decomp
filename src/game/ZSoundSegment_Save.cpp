// ZSoundSegment_Save -- 0x004A8640 -- save-game save of a sound segment: clears flag 0x40 in this+8, then streams its fields into the ZSaveGame.
//
//   uint32_t __thiscall ZSoundSegment_Save(void* this, void* stream);   // RET 4; EAX = (last stream-call EAX & 0xFFFFFF00) | 1
//
//   [this+8] &= ~0x40
//   stream << dword  [this+0x72]   (0x0042BDC0 : __thiscall on the stream, one stack arg, RET 4, returns the stream)
//   stream << word   [this+0x76]   (0x0042BD80, zero-extended)       stream << word [this+0x78]
//   stream << byte   [this+0x7A..0x7E] (0x0042BE00, zero-extended)
//   stream << dword  [this+0x7F],0x83,0x87,0x8B,0x8F,0x93,0x97  (unaligned dwords)
//   stream << byte   [this+0x9B],0x9C,0x9D
//   return AL = 1 (only AL written after the last stream call, bits 8..31 are that call's EAX)
//
// The three callees are ZSaveGame operator<< (int / short / bool) and all end in `mov eax,esi`, so the preceding EAX is the stream; plain calls are exact.
// Verified in the function lab (tests/lab/ZSoundSegment_Save.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSoundSegment_Save(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x72));
    h2::callThis<uint32_t>(0x0042BD80, stream, (uint32_t)h2::rd<uint16_t>(self, 0x76));
    h2::callThis<uint32_t>(0x0042BD80, stream, (uint32_t)h2::rd<uint16_t>(self, 0x78));
    h2::callThis<uint32_t>(0x0042BE00, stream, (uint32_t)h2::rd<uint8_t>(self, 0x7A));
    h2::callThis<uint32_t>(0x0042BE00, stream, (uint32_t)h2::rd<uint8_t>(self, 0x7B));
    h2::callThis<uint32_t>(0x0042BE00, stream, (uint32_t)h2::rd<uint8_t>(self, 0x7C));
    h2::callThis<uint32_t>(0x0042BE00, stream, (uint32_t)h2::rd<uint8_t>(self, 0x7D));
    h2::callThis<uint32_t>(0x0042BE00, stream, (uint32_t)h2::rd<uint8_t>(self, 0x7E));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x7F));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x83));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x87));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x8B));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x8F));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x93));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x97));
    h2::callThis<uint32_t>(0x0042BE00, stream, (uint32_t)h2::rd<uint8_t>(self, 0x9B));
    h2::callThis<uint32_t>(0x0042BE00, stream, (uint32_t)h2::rd<uint8_t>(self, 0x9C));
    const uint32_t s = h2::callThis<uint32_t>(0x0042BE00, stream, (uint32_t)h2::rd<uint8_t>(self, 0x9D));
    return (s & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
