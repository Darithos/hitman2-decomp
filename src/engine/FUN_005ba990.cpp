// FUN_005ba990 -- 0x005BA990 -- copy a 3-float vector (12 bytes) from `src` to this+0x24 and flag the object: this->0x3C |= 0x100000. Returns src[2] (the third dword).
//
//   uint32_t __thiscall FUN_005ba990(void* this, const uint32_t* src);        // RET 4; EAX = src[2], the third dword (`mov eax,[eax+8]`, full EAX; copied as a raw dword, no float load)
//
//   this[+0x24] = src[0]; this[+0x28] = src[1]; this[+0x2C] = src[2]; this->0x3C |= 0x100000;
//
// The reads and writes are interleaved exactly as in the original (read src[0], write +0x24, read src[1], write +0x28, ...): when src overlaps this+0x24.. a later read sees the earlier writes.
// Convention from the asm (ECX read first, `RET 4`) and the callers (0x00596BD7, 0x00596D7A: `push src ; call`, no `add esp`): __thiscall, one stack argument.
// Verified in the function lab (tests/lab/FUN_005ba990.cpp), including overlapping src. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ba990(void* self, void* /*edx*/, const void* src) {
    h2::wr<uint32_t>(self, 0x24, h2::rd<uint32_t>(src, 0));
    h2::wr<uint32_t>(self, 0x28, h2::rd<uint32_t>(src, 4));
    const uint32_t z = h2::rd<uint32_t>(src, 8);
    h2::wr<uint32_t>(self, 0x2C, z);
    h2::wr<uint32_t>(self, 0x3C, h2::rd<uint32_t>(self, 0x3C) | 0x100000u);
    return z;
}

} // namespace h2::impl
