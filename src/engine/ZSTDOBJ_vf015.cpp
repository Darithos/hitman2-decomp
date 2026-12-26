// ZSTDOBJ::vf015 -- 0x005F2C00 -- returns 0.
//
//   uint32_t __thiscall ZSTDOBJ_vf015(ZSTDOBJ* this);                // RET (no stack arguments)
//
// EAX at the RET: 0: `xor eax,eax` writes ALL of EAX (uint32_t, not bool).
// Verified in the function lab (tests/lab/ZSTDOBJ_vf015.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZSTDOBJ_vf015(void* /*self*/, void* /*edx*/) {
    return 0u;
}

} // namespace h2::impl
