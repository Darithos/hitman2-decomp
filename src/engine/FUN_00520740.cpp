// FUN_00520740 -- 0x00520740 -- ZHITMAN2 (callers 0x0051D586 in ToggleNightvisionGoggles, 0x00515E32 in ClassCommand): push control mode 1 (0x00520840(1)), then set the byte at +0x11EF.
//
//   uint32_t __thiscall FUN_00520740(void* this);        // plain RET, no stack argument; EAX = the result of 0x00520840
//
//   r = 0x00520840(this, 1) ;                             // __thiscall, ONE stack argument (RET 4): shifts the four-entry mode stack at +0x11F0..+0x1200 and stores the argument at +0x11F0
//   this->0x11EF = 1 ;
//   return r ;
//
// EAX AT THE RET: the result of 0x00520840 untouched (`pop esi ; ret`): it ends `mov eax,[esp+8]` (its argument) right before its only `ret 4`, so EAX is written in full on its single path
// (callee-EAX rule checked: not leaky), a plain call keeps the result.
// Verified in the function lab (tests/lab/FUN_00520740.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00520740(void* self, void* /*edx*/) {
    const uint32_t r = h2::callThis<uint32_t>(0x00520840, self, 1u);
    h2::wr<uint8_t>(self, 0x11EF, 1u);
    return r;
}

} // namespace h2::impl
