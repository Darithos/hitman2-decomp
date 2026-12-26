// FUN_0040ea90 -- 0x0040EA90 -- vtable stub (slots 0x0063B9F8 / 0x0063BB18): ignores its two arguments and returns -1.
//
//   uint32_t __thiscall FUN_0040ea90(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = 0xFFFFFFFF (`or eax,-1`, all of EAX)
//
// Verified in the function lab (tests/lab/FUN_0040ea90.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_0040ea90(void* /*self*/, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
