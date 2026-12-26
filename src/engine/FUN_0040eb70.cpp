// FUN_0040eb70 -- 0x0040EB70 -- a virtual method that returns 1: `mov eax,1 ; ret`.
//
//   uint32_t __thiscall FUN_0040eb70(void* this);                   // plain RET, no stack argument, ECX not read; vtable slots only (0x0063BB1C, 0x0063BB44, 0x0065C854, 0x0065E6A8)
//
//   return 1;                                                        // EAX = 1 in full
//
// Verified in the function lab (tests/lab/FUN_0040eb70.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_0040eb70(void* /*ecx*/, void* /*edx*/) {
    return 1u;
}

} // namespace h2::impl
