// ZAllocMany vtable slot 200 -- 0x00461050 -- clear the pending state if there is one.
//
//   bool __thiscall ZAllocMany_vf200(ZAllocMany* this);                      // RET, EAX = 0 or 1
//
// If the dword at +0x6E is non-zero: the dwords at +0x48, +0x6E and +0x62 are set to 0 and the result is true; otherwise nothing changes and the
// result is false. Verified in the function lab (tests/lab/ZAllocMany_vf200.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZAllocMany_vf200(void* self, void* /*edx*/) {
    if (rd<uint32_t>(self, 0x6E) == 0) return false;
    wr<uint32_t>(self, 0x48, 0);
    wr<uint32_t>(self, 0x6E, 0);
    wr<uint32_t>(self, 0x62, 0);
    return true;
}

} // namespace h2::impl
