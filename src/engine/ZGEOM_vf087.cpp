// ZGEOM vtable slot 87 -- 0x0043E7D0 -- call 0x0043E820(this, a1, a2) and return 0.
//
//   uint32_t __thiscall ZGEOM_vf087(ZGEOM* this, uint32_t a1, uint32_t a2);        // RET 8; EAX = 0 (xor eax,eax after the call: the callee's result is NOT returned)
//
// 0x0043E820 is a __thiscall callee (ECX = this untouched by the original, RET 8). a1 / a2 are forwarded as the raw dwords the original pushes (pushed a2 first, a1 last).
// The full EAX is cleared, so the result is a uint32_t 0 and not a bool.
// Verified in the function lab (tests/lab/ZGEOM_vf087.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf087(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x0043E820, self, a1, a2);
    return 0u;
}

} // namespace h2::impl
