// FUN_005e6e20 -- 0x005E6E20 -- read a 16-bit value at base + [this]: the low word of EAX is the word, the high word is the high word of the offset [this].
//
//   uint32_t __thiscall FUN_005e6e20(void* this, const void* base);      // RET 4 (~60 callers in 0x005D7xxx-0x005DBxxx, e.g. 0x005D7CD8 `push edi ; mov ecx,ebp ; call ; test ah,ah`)
//
//   off = [this] ;                                  // `mov eax,[ecx]`
//   return (off & 0xFFFF0000) | (uint16)[base + off] ;      // `mov ax,[ecx+eax*1]` replaces only AX: bits 16..31 stay the offset's (callers test AH)
//
// Verified in the function lab (tests/lab/FUN_005e6e20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e6e20(void* self, void* /*edx*/, const void* base) {
    const uint32_t off = h2::rd<uint32_t>(self, 0);
    const uint32_t w = h2::rd<uint16_t>(base, off);
    return (off & 0xFFFF0000u) | w;
}

} // namespace h2::impl
