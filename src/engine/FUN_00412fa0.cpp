// FUN_00412fa0 -- 0x00412FA0 -- address getter: returns this + 0x42 (`lea eax,[ecx+0x42] ; ret`).
//
//   void* __thiscall FUN_00412fa0(void* this);                  // plain RET, no stack argument; EAX = this + 0x42 (the whole EAX is written)
//
// Verified in the function lab (tests/lab/FUN_00412fa0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

void* __fastcall FUN_00412fa0(void* self, void* /*edx*/) {
    return static_cast<uint8_t*>(self) + 0x42;
}

} // namespace h2::impl
