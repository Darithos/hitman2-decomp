// FUN_005e7a70 -- 0x005E7A70 -- SDL engine: copy a 3-dword record: this.{+4,+8,+0} = src.{+4,+8,+0} (in that order); returns src[0].
//
//   uint32_t __thiscall FUN_005e7a70(void* this, const void* src);     // RET 4; caller 0x005E7244 (Process_t, `lea ecx,..` + push)
//
//   t = [src+4] ; [this+4] = t ; t = [src+8] ; [this+8] = t ; e = [src] ; [this] = e ; return e ;
// The loads and stores keep the original's order (src may overlap this; the lab drives src == this and shifted overlaps). EAX at the RET = e = [src] as read BEFORE the store to this+0
// (full EAX). Verified in the function lab (tests/lab/FUN_005e7a70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e7a70(void* self, void* /*edx*/, const void* src) {
    uint32_t t = h2::rd<uint32_t>(src, 4);
    h2::wr<uint32_t>(self, 4, t);
    t = h2::rd<uint32_t>(src, 8);
    h2::wr<uint32_t>(self, 8, t);
    const uint32_t e = h2::rd<uint32_t>(src, 0);
    h2::wr<uint32_t>(self, 0, e);
    return e;
}

} // namespace h2::impl
