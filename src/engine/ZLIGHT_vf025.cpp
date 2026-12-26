// ZLIGHT vtable slot 25 -- 0x00442D20 -- false when bit 0 of the byte at +0x14 is set, otherwise true when bit 2 of the byte at +0x18 is clear.
//
//   bool __thiscall ZLIGHT_vf025(ZLIGHT* this);                              // RET, bool in AL only (the rest of EAX is not written)
//
// Verified in the function lab (tests/lab/ZLIGHT_vf025.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZLIGHT_vf025(void* self, void* /*edx*/) {
    if (rd<uint8_t>(self, 0x14) & 1) return false;
    return (rd<uint8_t>(self, 0x18) & 0x4) == 0;
}

} // namespace h2::impl
