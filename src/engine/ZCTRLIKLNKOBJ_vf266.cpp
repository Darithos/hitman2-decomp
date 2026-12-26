// ZCTRLIKLNKOBJ::vf266 -- 0x0045B700 -- store the stack argument as a dword at this+0x201 (unaligned field) and return it.
//
//   uint32_t __thiscall ZCTRLIKLNKOBJ_vf266(ZCTRLIKLNKOBJ* this, uint32_t value);     // RET 4; EAX = value (the original: mov eax,[esp+4] ; mov [ecx+0x201],eax ; ret 4)
//
// this+0x201 (4 bytes, raw bits, no float conversion) = value;  return value;
// EAX at the RET: the argument itself, ALL 32 bits (callers may read it although the function looks void). EAX does not depend on the caller's EAX.
// Verified in the function lab (tests/lab/ZCTRLIKLNKOBJ_vf266.cpp): full EAX, post-state of the whole object. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::wr;

uint32_t __fastcall ZCTRLIKLNKOBJ_vf266(void* self, void* /*edx*/, uint32_t value) {
    wr<uint32_t>(self, 0x201, value);
    return value;
}

} // namespace h2::impl
