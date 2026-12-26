// ZPlayer vtable slot 264 -- 0x0045B820 -- bit 10 of the dword at +0x440.
//
//   bool __thiscall ZPlayer_vf264(ZPlayer* this);                            // RET, bool in AL (upper EAX bits are (flags >> 10) & ~1)
//
// Verified in the function lab (tests/lab/ZPlayer_vf264.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZPlayer_vf264(void* self, void* /*edx*/) {
    return ((rd<uint32_t>(self, 0x440) >> 10) & 1) != 0;
}

} // namespace h2::impl
