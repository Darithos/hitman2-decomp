// FUN_005ca3c0 -- 0x005CA3C0 -- vtable entry 0x0065F644 (table starting at 0x0065F640): [this+0x24] + [a+0x4C] - 1, or 0 when [a+0x4C] is 0.
//
//   uint32_t __thiscall FUN_005ca3c0(void* this, void* a);   // RET 4 (only referenced from the vtable at 0x0065F644: no direct caller); ECX read on the non-zero path
//
//   n = [a+0x4C] ; if (n == 0) return 0 ; return [this+0x24] + n - 1 ;
// EAX AT THE RET: written in full on both paths (the zero path leaves EAX = n = 0).
// Verified in the function lab (tests/lab/FUN_005ca3c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ca3c0(void* self, void* /*edx*/, void* a) {
    const uint32_t n = h2::rd<uint32_t>(a, 0x4C);
    if (n == 0u) return 0u;
    return h2::rd<uint32_t>(self, 0x24) + n - 1u;
}

} // namespace h2::impl
