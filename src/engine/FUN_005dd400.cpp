// FUN_005dd400 -- 0x005DD400 -- flag test on a script value header: bit 12 of the word at this+6.
//
//   uint32_t __thiscall FUN_005dd400(void* this);                // plain RET, no stack argument (the only caller, 0x005DB9C3: `mov ecx,ebp ; call ; test eax,eax`)
//
//   return (uint32_t)[this+6 (word)] & 0x1000 ;                  // `xor eax,eax ; mov ax,[ecx+6] ; and eax,0x1000`: all of EAX is written
// Verified in the function lab (tests/lab/FUN_005dd400.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dd400(void* self, void* /*edx*/) {
    return static_cast<uint32_t>(h2::rd<uint16_t>(self, 6)) & 0x1000u;
}

} // namespace h2::impl
