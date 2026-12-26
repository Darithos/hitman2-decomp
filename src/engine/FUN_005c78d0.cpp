// FUN_005c78d0 -- 0x005C78D0 -- setter for the (unaligned, packed) dword at this+0x1D; returns the value.
//
//   uint32_t __thiscall FUN_005c78d0(void* this, uint32_t value);     // RET 4 (caller 0x00456AA2 `push ..; mov ecx,..; call`; also a vtable slot at 0x0065F470); EAX = value (all of EAX)
//
//   eax = value ; [this+0x1D] = eax ; ret 4
//
// Verified in the function lab (tests/lab/FUN_005c78d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005c78d0(void* self, void* /*edx*/, uint32_t value) {
    h2::wr<uint32_t>(self, 0x1D, value);
    return value;
}

} // namespace h2::impl
