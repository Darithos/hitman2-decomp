// FUN_00412720 -- 0x00412720 -- address getter: returns this + 0x16 (`lea eax,[ecx+0x16] ; ret`).
//
//   void* __thiscall FUN_00412720(void* this);                  // plain RET, no stack argument; EAX = this + 0x16 (the whole EAX is written)
//
// Verified in the function lab (tests/lab/FUN_00412720.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

void* __fastcall FUN_00412720(void* self, void* /*edx*/) {
    return static_cast<uint8_t*>(self) + 0x16;
}

} // namespace h2::impl
