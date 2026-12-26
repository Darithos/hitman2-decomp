// FUN_00613360 -- 0x00613360 -- (zbonemodifybase.cpp) 1-based ragdoll entry number -> entry pointer: 0 for 0, this->0x24 (the "current" entry) for -1, else this->0x20 + 0x1DF * (number - 1).
//
//   uint32_t __thiscall FUN_00613360(void* this, uint32_t number);     // RET 4; EAX = the pointer (all of EAX written on every path)
//
//   if (number == 0) return 0 ;                         // EAX = number (= 0)
//   if (number == 0xFFFFFFFF) return [this+0x24] ;
//   return number * 0x1DF + [this+0x20] - 0x1DF ;       // `imul eax,eax,0x1DF ; lea eax,[eax+ecx-0x1DF]` (wraps mod 2^32)
// The inverse of FUN_00613320.
// Verified in the function lab (tests/lab/FUN_00613360.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00613360(void* self, void* /*edx*/, uint32_t number) {
    if (number == 0) return 0u;
    if (number == 0xFFFFFFFFu) return h2::rd<uint32_t>(self, 0x24);
    return number * 0x1DFu + h2::rd<uint32_t>(self, 0x20) - 0x1DFu;
}

} // namespace h2::impl
