// ZPICOBJ vtable slot 128 -- 0x0049D860 -- stub that ignores its two stack arguments and returns 0.
//
//   uint32_t __thiscall ZPICOBJ_vf128(ZPICOBJ* this, uint32_t a1, uint32_t a2);        // RET 8; EAX = 0 (`xor eax,eax`: a FULL write of EAX)
//
// The original is `xor eax,eax; ret 8`: nothing is read or written, ECX / the arguments are unused. The result is a full 32-bit 0 (never a bool: callers test all of EAX).
// Verified in the function lab (tests/lab/ZPICOBJ_vf128.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall ZPICOBJ_vf128(void* /*self*/, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    return 0u;
}

} // namespace h2::impl
