// FUN_004d1800 -- 0x004D1800 -- (this-adjusting getter in the vtables 0x00652D84 slot 2 = 0x00652D8C, 0x00652E3C slot 2 = 0x00652E44, 0x00652EF8 slot 2 = 0x00652F00) return the
// dword stored just BEFORE the embedded base: `this` is outer + 0x72 and [this - 4] is the outer object's link.
//
//   uint32_t __thiscall FUN_004d1800(void* this);           // plain RET, no stack argument; EAX = *(uint32_t*)(this - 4) (all of EAX)
//
//   mov eax,[ecx-4] ; ret
//
// Verified in the function lab (tests/lab/FUN_004d1800.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d1800(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(static_cast<const uint8_t*>(self) - 4, 0);
}

} // namespace h2::impl
