// ZAllocMany::vf179 -- 0x00422720 -- return this+0x34 (the address of an embedded member, not a load).
//
//   uint32_t __thiscall ZAllocMany_vf179(ZAllocMany* this);                    // RET; EAX = this + 0x34   (the original: lea eax,[ecx+0x34] ; ret)
//
// EAX at the RET: the pointer value this+0x34, all 32 bits. Nothing is read or written.
// Verified in the function lab (tests/lab/ZAllocMany_vf179.cpp): full EAX, post-state. Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall ZAllocMany_vf179(void* self, void* /*edx*/) {
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x34u;
}

} // namespace h2::impl
