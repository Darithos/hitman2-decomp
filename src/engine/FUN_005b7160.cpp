// FUN_005b7160 -- 0x005B7160 -- is the argument the address of the embedded member at this+4?
//
//   uint32_t __thiscall FUN_005b7160(void* this, uint32_t a1);      // RET 4; EAX = 0 or 1 in all of EAX (`xor eax,eax ; cmp edx,ecx ; setz al`); vtable slot only (0x0065F3FC), no direct caller
//
//   return a1 == (uint32_t)this + 4;                                // ECX is read (`add ecx,4`) and never dereferenced
//
// Verified in the function lab (tests/lab/FUN_005b7160.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005b7160(void* self, void* /*edx*/, uint32_t a1) {
    return a1 == (uint32_t)(uintptr_t)self + 4u ? 1u : 0u;
}

} // namespace h2::impl
