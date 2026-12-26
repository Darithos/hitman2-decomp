// ZWINOBJSPRITEHOLDER constructor -- 0x005AE590 -- initialise the holder: vtable 0x0063B438, empty chunk list, chunk sizes 0x20, element size 1.
//
//   ZWINOBJSPRITEHOLDER* __thiscall ZWINOBJSPRITEHOLDER_ctor(ZWINOBJSPRITEHOLDER* this);     // RET, returns this in EAX
//
//   +0x00 = 0x0063B438 (vtable)   +0x04 = 0   +0x08 = 0   +0x0C = 0x20   +0x10 = 0x20   +0x14 = 0   +0x18 = 1
//
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWINOBJSPRITEHOLDER_ctor(void* self, void* /*edx*/) {
    wr<uint32_t>(self, 0x10, 0x20);
    wr<uint32_t>(self, 0x14, 0);
    wr<uint32_t>(self, 0x18, 1);
    wr<uint32_t>(self, 0x0C, 0x20);
    wr<uint32_t>(self, 0x04, 0);
    wr<uint32_t>(self, 0x08, 0);
    wr<uint32_t>(self, 0x00, 0x0063B438);
    return self;
}

} // namespace h2::impl
