// ZLIGHT vtable slot 134 -- 0x0043A540 -- bit 3 (0x8) of the dword at +0x18.
//
//   bool __thiscall ZLIGHT_vf134(ZLIGHT* this);                              // RET, bool in AL (upper EAX bits are (flags >> 3) & ~1)
//
// Verified in the function lab (tests/lab/ZLIGHT_vf134.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZLIGHT_vf134(void* self, void* /*edx*/) {
    return ((rd<uint32_t>(self, 0x18) >> 3) & 1) != 0;
}

} // namespace h2::impl
