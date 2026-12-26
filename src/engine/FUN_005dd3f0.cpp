// FUN_005dd3f0 -- 0x005DD3F0 -- flag test on a script value header: bit 15 of the word at this+6.
//
//   uint32_t __thiscall FUN_005dd3f0(void* this);                // plain RET, no stack argument (callers 0x005DBA54, 0x005D9DAA, ... : `mov ecx,.. ; call ; test eax,eax`)
//
//   return (uint32_t)[this+6 (word)] & 0x8000 ;                  // `xor eax,eax ; mov ax,[ecx+6] ; and eax,0x8000`: all of EAX is written, the callers test the whole register
// Verified in the function lab (tests/lab/FUN_005dd3f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dd3f0(void* self, void* /*edx*/) {
    return static_cast<uint32_t>(h2::rd<uint16_t>(self, 6)) & 0x8000u;
}

} // namespace h2::impl
