// FUN_005fa5e0 -- 0x005FA5E0 -- vtable slot 18 (0x006616A0) of the class with vtable 0x00661658 (also slot 18 of 0x006616D0, 0x00661C08, 0x00661DA8, 0x00661F58): next index, wrapping to 0
// when the stored value is 1.
//
//   uint32_t __thiscall FUN_005fa5e0(void* this);                    // plain RET, no stack argument (vtable-only: no direct caller); EAX = a full 32-bit value
//
//   v = [this+0x4099] ; return v == 1 ? 0 : v + 1 ;                  // `cmp eax,1 ; jnz inc ; xor eax,eax ; ret` / `inc eax ; ret` (the wrap is 32-bit)
//
// Verified in the function lab (tests/lab/FUN_005fa5e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fa5e0(void* self, void* /*edx*/) {
    const uint32_t v = h2::rd<uint32_t>(self, 0x4099);
    return v == 1u ? 0u : v + 1u;
}

} // namespace h2::impl
