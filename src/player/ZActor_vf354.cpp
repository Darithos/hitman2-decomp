// ZActor_vf354 -- 0x00465680 -- stores the LOW BYTE of its argument at this+0x5A8; `mov al,[esp+4]` defines only AL, so EAX = (caller's EAX on entry & 0xFFFFFF00) | al.
//
//   uint32_t __thiscall ZActor_vf354(void* this, uint32_t value);   // RET 4; only AL defined (hook parameter entryEax)
//
// EAX at the ret: AL = byte, EAX bits 8..31 = caller's EAX.
// Verified in the function lab (tests/lab/ZActor_vf354.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZActor_vf354(void* self, uint32_t entryEax, uint32_t value) {
    const uint32_t al = value & 0xFFu;
    h2::wr<uint8_t>(self, 0x5A8, (uint8_t)al);
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
