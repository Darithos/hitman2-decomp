// FUN_004129e0 -- 0x004129E0 -- address getter: returns this + 0x3A (`lea eax,[ecx+0x3A] ; ret`).
//
//   void* __thiscall FUN_004129e0(void* this);                  // plain RET, no stack argument; EAX = this + 0x3A (the whole EAX is written)
//
// Verified in the function lab (tests/lab/FUN_004129e0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

void* __fastcall FUN_004129e0(void* self, void* /*edx*/) {
    return static_cast<uint8_t*>(self) + 0x3A;
}

} // namespace h2::impl
