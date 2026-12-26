// ZLIGHT vtable slot 136 -- 0x0043A560 -- bit 4 (0x10) of the dword at +0x18.
//
//   bool __thiscall ZLIGHT_vf136(ZLIGHT* this);                              // RET, bool in AL (upper EAX bits are (flags >> 4) & ~1)
//
// Verified in the function lab (tests/lab/ZLIGHT_vf136.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZLIGHT_vf136(void* self, void* /*edx*/) {
    return ((rd<uint32_t>(self, 0x18) >> 4) & 1) != 0;
}

} // namespace h2::impl
