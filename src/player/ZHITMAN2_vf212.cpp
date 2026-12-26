// ZHITMAN2 vtable slot 212 -- 0x00520650 -- copy a 3-dword vector into the object that +0x1252 points to (at its +0x248, +0x24C, +0x250); nothing if
// that pointer is null.
//
//   void* __thiscall ZHITMAN2_vf212(ZHITMAN2* this, const uint32_t src[3]);  // RET 4; EAX = the object at +0x1252 (null if there is none); callers use it
//
// The three copies are interleaved (read src[0], write, read src[1], write, ...), so a source that overlaps the destination behaves as in the
// original. EAX: the dword loaded from +0x1252 at entry stays in EAX on both paths (null: early return with EAX = 0). Verified in the function lab (tests/lab/ZHITMAN2_vf212.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZHITMAN2_vf212(void* self, void* /*edx*/, const void* src) {
    void* dst = rdp(self, 0x1252);
    if (!dst) return dst;
    wr<uint32_t>(dst, 0x248, rd<uint32_t>(src, 0x0));
    wr<uint32_t>(dst, 0x24C, rd<uint32_t>(src, 0x4));
    wr<uint32_t>(dst, 0x250, rd<uint32_t>(src, 0x8));
    return dst;
}

} // namespace h2::impl
