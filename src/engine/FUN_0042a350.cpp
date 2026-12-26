// FUN_0042a350 -- 0x0042A350 -- identity: returns its single stack argument (vtable slot, data reference 0x0063F648, no direct caller).
//
//   uint32_t __stdcall FUN_0042a350(uint32_t a);                  // RET 4; ECX is not read; EAX = a, all of EAX
//
// A vtable slot: the receiver is passed in ECX by the caller but ignored.
// Verified in the function lab (tests/lab/FUN_0042a350.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_0042a350(void* /*ecx*/, void* /*edx*/, uint32_t a) {
    return a;
}

} // namespace h2::impl
