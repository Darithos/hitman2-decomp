// FUN_004d1810 -- 0x004D1810 -- (this-adjusting getter in the vtables 0x00652D84 slot 10 = 0x00652DAC, 0x00652E3C slot 10 = 0x00652E64) return the outer object: `this - 0x72` (`this` is the embedded base at
// outer + 0x72).
//
//   uint32_t __thiscall FUN_004d1810(void* this);           // plain RET, no stack argument; EAX = this - 0x72 (all of EAX); no memory access
//
//   lea eax,[ecx-0x72] ; ret
//
// Verified in the function lab (tests/lab/FUN_004d1810.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_004d1810(void* self, void* /*edx*/) {
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) - 0x72u;
}

} // namespace h2::impl
