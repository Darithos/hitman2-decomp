// ZCar_vf211 -- 0x00591B20 -- store the stack argument into the dword at this+0x101C.
//
//   uint32_t __thiscall ZCar_vf211(ZCar* this, uint32_t value);   // RET 4; EAX = value
//
// EAX = the argument (mov eax,[esp+4] is left in EAX).
// Verified in the function lab (tests/lab/ZCar_vf211.cpp), full 32-bit EAX and the written memory compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZCar_vf211(void* self, void* /*edx*/, uint32_t a0) {
    h2::wr<uint32_t>(self, 0x101C, a0);
    return a0;
}

} // namespace h2::impl
