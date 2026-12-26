// ZPlayer vtable slot 261 -- 0x0045B810 -- bit 1 of the dword at +0x440.
//
//   bool __thiscall ZPlayer_vf261(ZPlayer* this);                            // RET, bool in AL (upper EAX bits are (flags >> 9))
//
// Verified in the function lab (tests/lab/ZPlayer_vf261.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZPlayer_vf261(void* self, void* /*edx*/) {
    return ((rd<uint32_t>(self, 0x440) >> 1) & 1) != 0;
}

} // namespace h2::impl
