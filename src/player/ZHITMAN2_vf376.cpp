// ZHITMAN2 vtable slot 376 -- 0x005132D0 -- write the constant vector (40.0, 95.0, 40.0) into the caller's buffer and return the buffer.
//
//   void* __thiscall ZHITMAN2_vf376(ZHITMAN2* this, uint32_t out[3]);         // RET 4; EAX = `out` (the argument pointer), callers use it
//
// The bit patterns are 0x42200000, 0x42BE0000, 0x42200000. `this` is not used.
// EAX AT THE RET: the original does `MOV EAX,[ESP+4]` first and never touches EAX again, so it returns its argument (until 2026-10-11 this was declared void and a
// hooked version left junk in EAX). Verified in the function lab (tests/lab/ZHITMAN2_vf376.cpp, EAX compared as an offset into the buffer). Hooked in the played set.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZHITMAN2_vf376(void* /*self*/, void* /*edx*/, void* out) {
    wr<uint32_t>(out, 0x0, 0x42200000);
    wr<uint32_t>(out, 0x4, 0x42BE0000);
    wr<uint32_t>(out, 0x8, 0x42200000);
    return out;
}

} // namespace h2::impl
