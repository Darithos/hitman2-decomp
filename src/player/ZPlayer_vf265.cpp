// ZPlayer vtable slot 265 -- 0x0045B830 -- bit 18 of the dword at +0x440.
//
//   bool __thiscall ZPlayer_vf265(ZPlayer* this);                            // RET, bool in AL (upper EAX bits are (flags >> 18) & ~1)
//
// Verified in the function lab (tests/lab/ZPlayer_vf265.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZPlayer_vf265(void* self, void* /*edx*/) {
    return ((rd<uint32_t>(self, 0x440) >> 18) & 1) != 0;
}

} // namespace h2::impl
