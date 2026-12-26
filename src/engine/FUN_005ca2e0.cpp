// FUN_005ca2e0 -- 0x005CA2E0 -- vtable entry 0x0065F660 (table starting at 0x0065F640): [this+0xC] + [a+0x48] when [a+0x48] >= 0, else 0.
//
//   uint32_t __thiscall FUN_005ca2e0(void* this, void* a);   // RET 4 (only referenced from the vtable at 0x0065F660: no direct caller); ECX read on the non-negative path
//
//   d = (int)[a+0x48] ; if (d < 0) return 0 ; return [this+0xC] + d ;
// EAX AT THE RET: written in full on both paths (`xor eax,eax` / `add eax,edx`).
// Verified in the function lab (tests/lab/FUN_005ca2e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ca2e0(void* self, void* /*edx*/, void* a) {
    const int32_t d = h2::rd<int32_t>(a, 0x48);
    if (d < 0) return 0u;
    return h2::rd<uint32_t>(self, 0xC) + static_cast<uint32_t>(d);
}

} // namespace h2::impl
