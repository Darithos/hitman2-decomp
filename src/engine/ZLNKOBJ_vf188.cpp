// ZLNKOBJ vtable slot 188 -- 0x0047BD30 -- fill 4 dwords at `out` with 0x7E967699 (about 1.0e38f, a "very large" sentinel).
// 
//   uint32_t* __thiscall ZLNKOBJ_vf188(ZLNKOBJ* this, uint32_t out[4], uint32_t unused1, uint32_t unused2);   // RET 0xC; the two extra arguments are not used; RETURNS out (arg1; EAX = the argument, callers use it)
//
// Verified in the function lab (tests/lab/ZLNKOBJ_vf188.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZLNKOBJ_vf188(void* /*self*/, void* /*edx*/, void* out, uint32_t /*unused1*/, uint32_t /*unused2*/) {
    for (uintptr_t off = 0; off < 16; off += 4) wr<uint32_t>(out, off, 0x7E967699u);
    return out;
}

} // namespace h2::impl
