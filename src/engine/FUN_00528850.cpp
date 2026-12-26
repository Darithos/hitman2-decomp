// FUN_00528850 -- 0x00528850 -- setter (vtable slots 0x00659644 / 0x00659664 / 0x00659684 / 0x006596B0 of the control helper classes): store the argument at this+0x14.
//
//   uint32_t __thiscall FUN_00528850(void* this, uint32_t v);     // RET 4; EAX = v (`mov eax,[esp+4]`, all of EAX)
//
//   this->[0x14] = v;                            // a float bit pattern copied with plain `mov` (no x87)
//   return v;
//
// Verified in the function lab (tests/lab/FUN_00528850.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00528850(void* self, void* /*edx*/, uint32_t v) {
    h2::wr<uint32_t>(self, 0x14, v);
    return v;
}

} // namespace h2::impl
