// ZRangeNotify_Save -- 0x004A0220 -- save-game save of a range notifier: clears flag 0x40 in this+8, streams its fields, then saves every ZRangeHalfing of the list at this+0xA6 (count at this+0x96) and the one at this+0xA2.
//
//   uint32_t __thiscall ZRangeNotify_Save(void* this, void* stream);   // RET 4; EAX = (last 0x004A0C80 EAX & 0xFFFFFF00) | 1
//
//   [this+8] &= ~0x40
//   stream << dword [0x76],[0x7A]   (0x0042BDC0: __thiscall on the stream, one stack arg, RET 4, returns the stream)
//   stream << word  [0x7E],[0x80]   (0x0042BD80, zero-extended)
//   stream << dword [0x82],[0x86],[0x8A],[0x8E],[0x92]
//   stream << word  [0x9A],[0x9C],[0x9E]
//   stream << byte  [0xA0],[0xA1]   (0x0042BE00, zero-extended)
//   stream << dword [0x72]
//   if ([this+0x96] != 0) { i = 0; do { node = [[this+0xA6] + 4*i]; 0x004A0C80(node, stream); ++i; } while (i != [this+0x96]); }   // do-while with `!=`; array pointer and count re-read each pass
//   0x004A0C80([this+0xA2], stream);
//   return AL = 1 over the EAX of the last call (0x004A0C80, thiscall, one stack arg, RET 4; it starts by loading EAX itself, so no preload is needed)
//
// Verified in the function lab (tests/lab/ZRangeNotify_Save.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZRangeNotify_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 0x8);
    const uint32_t d76 = h2::rd<uint32_t>(self, 0x76);
    h2::wr<uint32_t>(self, 0x8, flags & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDC0, stream, d76);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x7A));
    h2::callThis<uint32_t>(0x0042BD80, stream, (uint32_t)h2::rd<uint16_t>(self, 0x7E));
    h2::callThis<uint32_t>(0x0042BD80, stream, (uint32_t)h2::rd<uint16_t>(self, 0x80));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x82));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x86));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x8A));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x8E));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x92));
    h2::callThis<uint32_t>(0x0042BD80, stream, (uint32_t)h2::rd<uint16_t>(self, 0x9A));
    h2::callThis<uint32_t>(0x0042BD80, stream, (uint32_t)h2::rd<uint16_t>(self, 0x9C));
    h2::callThis<uint32_t>(0x0042BD80, stream, (uint32_t)h2::rd<uint16_t>(self, 0x9E));
    h2::callThis<uint32_t>(0x0042BE00, stream, (uint32_t)h2::rd<uint8_t>(self, 0xA0));
    h2::callThis<uint32_t>(0x0042BE00, stream, (uint32_t)h2::rd<uint8_t>(self, 0xA1));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x72));
    if (h2::rd<uint32_t>(self, 0x96) != 0) {
        uint32_t i = 0;
        do {
            void* const arr = h2::rdp(self, 0xA6);
            void* const node = h2::rdp(arr, 4 * i);
            h2::callThis<uint32_t>(0x004A0C80, node, stream);
            ++i;
        } while (i != h2::rd<uint32_t>(self, 0x96));
    }
    const uint32_t s = h2::callThis<uint32_t>(0x004A0C80, h2::rdp(self, 0xA2), stream);
    return (s & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
