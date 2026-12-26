// ZCTRLIKLNKOBJ::vf257 -- 0x0046F850 -- return the dword at this+0x1F9 (unaligned field).
//
//   uint32_t __thiscall ZCTRLIKLNKOBJ_vf257(ZCTRLIKLNKOBJ* this);                     // RET; EAX = *(uint32_t*)(this+0x1F9)  (the original: mov eax,[ecx+0x1F9] ; ret)
//
// EAX at the RET: the whole dword, all 32 bits (mov eax,dword ptr, not a byte/word load). Does not depend on the caller's EAX. Nothing is written.
// Verified in the function lab (tests/lab/ZCTRLIKLNKOBJ_vf257.cpp): full EAX, post-state. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;

uint32_t __fastcall ZCTRLIKLNKOBJ_vf257(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x1F9);
}

} // namespace h2::impl
