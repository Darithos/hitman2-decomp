// FUN_005dce40 -- 0x005DCE40 -- setter: [this+0x3C] = a1; returns a1.
//
//   uint32_t __thiscall FUN_005dce40(void* this, uint32_t a1);      // RET 4; caller 0x005D608B (in FUN_005d6070)
//
//   [this+0x3C] = a1 ; return a1 ;                                  // `mov eax,[esp+4] ; mov [ecx+0x3c],eax` : EAX = the argument
//
// Verified in the function lab (tests/lab/FUN_005dce40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dce40(void* self, void* /*edx*/, uint32_t a1) {
    h2::wr<uint32_t>(self, 0x3C, a1);
    return a1;
}

} // namespace h2::impl
