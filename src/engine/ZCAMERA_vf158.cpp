// ZCAMERA::vf158 -- 0x004355F0 -- return the dword at this+0x18E (unaligned field).
//
//   uint32_t __thiscall ZCAMERA_vf158(ZCAMERA* this);                     // RET; EAX = *(uint32_t*)(this+0x18E)  (the original: mov eax,[ecx+0x18E] ; ret)
//
// EAX at the RET: the whole dword, all 32 bits (mov eax,dword ptr, not a byte/word load). Does not depend on the caller's EAX. Nothing is written.
// Verified in the function lab (tests/lab/ZCAMERA_vf158.cpp): full EAX, post-state. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;

uint32_t __fastcall ZCAMERA_vf158(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x18E);
}

} // namespace h2::impl
