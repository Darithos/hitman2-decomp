// FUN_00527890 -- 0x00527890 -- virtual method (vtable slots at 0x0065955C and 0x006595A4, no direct caller): returns the constant 9 (`mov eax,9 ; ret`).
//
//   uint32_t __thiscall FUN_00527890(void* this);     // plain RET, no stack argument, ECX not read; EAX = 9 in full (`mov eax,imm`)
//
// Verified in the function lab (tests/lab/FUN_00527890.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_00527890(void* /*self*/, void* /*edx*/) {
    return 9u;
}

} // namespace h2::impl
