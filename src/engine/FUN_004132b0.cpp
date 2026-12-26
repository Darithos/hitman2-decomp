// FUN_004132b0 -- 0x004132B0 -- vtable 0x0063BD3C slot 8 (0x0063BD5C): returns the address of the member at this+0x12.
//
//   void* __thiscall FUN_004132b0(void* this);          // RET (no stack argument); EAX = this + 0x12 (LEA EAX,[ECX+0x12]; full EAX)
//
// Reached through the vtable only. Pure pointer arithmetic: the receiver is never dereferenced.
// Verified in the function lab (tests/lab/FUN_004132b0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_004132b0(void* self, void* /*edx*/) {
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x12u;
}

} // namespace h2::impl
