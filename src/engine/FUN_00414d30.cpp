// FUN_00414d30 -- 0x00414D30 -- vtable slot 72 (0x0063BE98) of the class at vtable 0x0063BD78: step the linear congruential generator in the dword at this+0x1948 and return 15 bits of it.
//
//   uint32_t __thiscall FUN_00414d30(void* this, uint32_t a1, uint32_t a2);     // RET 8 (both arguments ignored); EAX = (state >> 8) & 0x7FFF, full EAX
//
// state = [this+0x1948] * 0x10DCD + 1  (32-bit wrap, IMUL then INC);  [this+0x1948] = state;  return ((int32)state >> 8) & 0x7FFF;   // SAR, then AND: the mask removes the sign copies
//
// This is the slot FUN_00414d50 calls (`this->vf72(a1, a2)`).
// Verified in the function lab (tests/lab/FUN_00414d30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00414d30(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    const uint32_t state = h2::rd<uint32_t>(self, 0x1948) * 0x10DCDu + 1u;
    h2::wr<uint32_t>(self, 0x1948, state);
    return static_cast<uint32_t>(static_cast<int32_t>(state) >> 8) & 0x7FFFu;
}

} // namespace h2::impl
