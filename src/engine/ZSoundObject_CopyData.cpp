// ZSoundObject_CopyData -- 0x00454300 -- copy the sound parameters of another sound object into this one (zsndobj.cpp, ZSNDOBJ family): 24 dwords field by field, in the original's order.
//
//   uint32_t __thiscall ZSoundObject_CopyData(void* this, const void* src);     // RET 4; EAX = [src+0x34] (the last dword loaded, full EAX)
//
//   copies (dst = this, in this order): +0x58 +0x5C +0x50 +0x54 +0x40 +0x44 +0x48 +0x4C +0x08, then +0x64 only when this != src (`lea` of both +0x64 addresses compared),
//   then +0x68 +0x70 +0x74 +0x7C +0x78 +0x3C +0x28 +0x60 +0x2C +0x30 +0x34.
//
// Every dword is loaded and stored before the next one (a possibly overlapping or identical src / this behaves like the original). EAX at the RET is the last load, `[src+0x34]`: the value, in full.
// Convention from the asm: ECX is stored through before it is written, one stack argument, `RET 4`: thiscall. ESI is saved and restored by the original (only for its `cmp`), not needed here.
// Size 143. Verified in the function lab (tests/lab/ZSoundObject_CopyData.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZSoundObject_CopyData(void* self, void* /*edx*/, const void* src) {
    static const uint8_t k1[] = {0x58, 0x5C, 0x50, 0x54, 0x40, 0x44, 0x48, 0x4C, 0x08};
    static const uint8_t k2[] = {0x68, 0x70, 0x74, 0x7C, 0x78, 0x3C, 0x28, 0x60, 0x2C, 0x30};
    for (const uint8_t off : k1) h2::wr<uint32_t>(self, off, h2::rd<uint32_t>(src, off));
    if (static_cast<const uint8_t*>(self) + 0x64 != static_cast<const uint8_t*>(src) + 0x64) h2::wr<uint32_t>(self, 0x64, h2::rd<uint32_t>(src, 0x64));
    for (const uint8_t off : k2) h2::wr<uint32_t>(self, off, h2::rd<uint32_t>(src, off));
    const uint32_t last = h2::rd<uint32_t>(src, 0x34);
    h2::wr<uint32_t>(self, 0x34, last);
    return last;
}

} // namespace h2::impl
