// ZAllocMany::vf198 -- 0x0040EAA0 -- ignore both arguments and return 0.
//
//   uint32_t __thiscall ZAllocMany_vf198(ZAllocMany* this, uint32_t a, uint32_t b);   // RET 8 (two stack arguments, popped but never read); EAX = 0
//
// The original is `xor eax,eax ; ret 8`: EAX is set in FULL (0u, never a bool). ECX (this) is not used and nothing is written.
// Verified in the function lab (tests/lab/ZAllocMany_vf198.cpp): full EAX, post-state, and the stack stays balanced (original and mine both pop 8). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall ZAllocMany_vf198(void* /*self*/, void* /*edx*/, uint32_t /*a*/, uint32_t /*b*/) {
    return 0u;
}

} // namespace h2::impl
