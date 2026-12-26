// ZPlayer_vf350 -- 0x0045B7B0 -- getter: return the byte at this+0x578.
//
//   uint32_t __thiscall ZPlayer_vf350(void* this);                       // RET; only AL is defined, EAX bits 8..31 are the CALLER's EAX on entry
//
// EAX at the RET: mov al,[ecx+0x578] ; ret  -> AL = the byte, bits 8..31 = entry EAX. Hence `uint32_t entryEax` as second parameter (the hook stub copies
// the caller's EAX into EDX) and the result (entryEax & 0xFFFFFF00) | byte.
// Verified in the function lab (tests/lab/ZPlayer_vf350.cpp): full 32-bit EAX compared against the original called through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf350(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | rd<uint8_t>(self, 0x578);
}

} // namespace h2::impl
