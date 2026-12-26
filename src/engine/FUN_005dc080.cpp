// FUN_005dc080 -- 0x005DC080 -- getter: the type tag byte of a script value cell, zero-extended.
//
//   uint32_t __thiscall FUN_005dc080(void* this);                   // plain RET, no stack argument; caller 0x005DB216 (`lea ecx,[esp+0x10] ; call ; dec eax ; je ..`)
//
//   return (uint32_t)(byte)[this+4] ;                               // `movzx eax,byte ptr [ecx+4]`: all of EAX is written (0..255)
//
// Verified in the function lab (tests/lab/FUN_005dc080.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dc080(void* self, void* /*edx*/) {
    return h2::rd<uint8_t>(self, 4);
}

} // namespace h2::impl
