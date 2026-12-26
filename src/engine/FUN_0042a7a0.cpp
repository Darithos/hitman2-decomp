// FUN_0042a7a0 -- 0x0042A7A0 -- address of the embedded member at this+0x104 (callers FUN_0057BF20 0x0057C26D, FUN_0052F420 0x0052F4AF, 0x0057B95B).
//
//   void* __thiscall FUN_0042a7a0(void* this);                    // plain RET, no stack argument; EAX = this + 0x104 (`lea eax,[ecx+0x104]`), all of EAX
//
// Verified in the function lab (tests/lab/FUN_0042a7a0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

void* __fastcall FUN_0042a7a0(void* self, void* /*edx*/) {
    return static_cast<uint8_t*>(self) + 0x104;
}

} // namespace h2::impl
