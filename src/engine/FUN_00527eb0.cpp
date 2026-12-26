// FUN_00527eb0 -- 0x00527EB0 -- a vtable-only method (referenced from the vtable data at 0x006595E4): returns the constant 8.
//
//   uint32_t __thiscall FUN_00527eb0(void* this);     // plain RET, no stack argument, ECX never read; EAX = 8 (`mov eax,8`: all of EAX)
//
// Only vtable-slot caller (0x006595E4); no ECX, EDX or stack input.
// Verified in the function lab (tests/lab/FUN_00527eb0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_00527eb0(void* /*self*/, void* /*edx*/) {
    return 8u;
}

} // namespace h2::impl
