// ZTreeGroup_vf188 -- 0x004569F0 -- returns the byte at this+0x76 in AL (EAX bits 8..31 are the caller's).
//
//   uint8_t __thiscall ZTreeGroup_vf188(void* this);   // RET; AL only
//
// EAX at the RET: `mov al,[ecx+0x76]` defines ONLY AL: bits 8..31 are the CALLER's EAX on entry -> `entryEax` (the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/ZTreeGroup_vf188.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTreeGroup_vf188(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | rd<uint8_t>(self, 0x76);
}

} // namespace h2::impl
