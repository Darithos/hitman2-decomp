// FUN_0059c1f0 -- 0x0059C1F0 -- forward to FUN_0059c210 with the same argument and return this (timeslicing.h).
//
//   void* __thiscall FUN_0059c1f0(void* this, uint32_t a);      // RET 4
//
//   FUN_0059c210(this, a) ;           // __thiscall, 1 stack argument (RET 4), result ignored
//   return this ;                      // `mov eax,esi` (ESI = this kept across the call)
// Callers: 0x005A0902 (FUN_005a08f0, passes 0).
// Verified in the function lab (tests/lab/FUN_0059c1f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059c1f0(void* self, void* /*edx*/, uint32_t a) {
    h2::callThis<uint32_t>(0x0059C210, self, a);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
