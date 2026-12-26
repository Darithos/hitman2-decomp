// FUN_005ca3a0 -- 0x005CA3A0 -- vtable entry 0x0065F678 (table starting at 0x0065F640): [this+8] + [a] + 1 (a pointer to the element addressed by an index).
//
//   uint32_t __thiscall FUN_005ca3a0(void* this, uint32_t* a);   // RET 4 (only referenced from the vtable at 0x0065F678: no direct caller); ECX read
//
//   return [this+8] + [a] + 1 ;                                  // `lea eax,[eax+edx+1]`, 32-bit wrap
// EAX AT THE RET: the sum, in full.
// Verified in the function lab (tests/lab/FUN_005ca3a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ca3a0(void* self, void* /*edx*/, void* a) {
    return h2::rd<uint32_t>(self, 8) + h2::rd<uint32_t>(a, 0) + 1u;
}

} // namespace h2::impl
