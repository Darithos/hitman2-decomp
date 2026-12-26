// FUN_005dd440 -- 0x005DD440 -- the low nibble of the byte at this+6 of a script value header (its type code).
//
//   uint32_t __thiscall FUN_005dd440(void* this);                // plain RET, no stack argument (the only caller, 0x005DA8CA: `mov ecx,ebp ; call ; cmp al,3`)
//
//   return [this+6 (byte)] & 0xF ;                               // `xor eax,eax ; mov al,[ecx+6] ; and eax,0xF`: all of EAX is written
// Verified in the function lab (tests/lab/FUN_005dd440.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dd440(void* self, void* /*edx*/) {
    return static_cast<uint32_t>(h2::rd<uint8_t>(self, 6)) & 0xFu;
}

} // namespace h2::impl
