// FUN_005ee9f0 -- 0x005EE9F0 -- setter: [this+0x4A04] = a, returns true in AL. Vtable slot (data refs 0x006614BC, 0x006618AC).
//
//   uint32_t __thiscall FUN_005ee9f0(void* this, uint32_t a);   // RET 4; EAX = (a & 0xFFFFFF00) | 1: `mov eax,[esp+4]` loads a, `mov al,1` replaces only AL
//
// Not a plain 0/1 return: bits 8..31 of EAX are bits 8..31 of the argument (a caller that tests EAX instead of AL would see them).
// Verified in the function lab (tests/lab/FUN_005ee9f0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ee9f0(void* self, void* /*edx*/, uint32_t a) {
    h2::wr<uint32_t>(self, 0x4A04, a);
    return (a & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
