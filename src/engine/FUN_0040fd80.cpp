// FUN_0040fd80 -- 0x0040FD80 -- "is this 64-bit value zero": true when both stack dwords are 0.
//
//   uint32_t __thiscall FUN_0040fd80(void* this /*unused*/, uint32_t lo, uint32_t hi);     // RET 8: two stack arguments; ECX not read; vtable slot 66 of the class at 0x0063BA40 (data ref 0x0063BB48)
//
//   eax = lo | hi ; neg eax ; sbb eax,eax ; inc eax                  // CF after `neg` = (eax != 0): eax = -1 or 0, +1 = 0 or 1
//   return ((lo | hi) == 0) ? 1 : 0;                                  // ALL of EAX (0 or 1)
//
// Verified in the function lab (tests/lab/FUN_0040fd80.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_0040fd80(void* /*ecx*/, void* /*edx*/, uint32_t lo, uint32_t hi) {
    return ((lo | hi) == 0u) ? 1u : 0u;
}

} // namespace h2::impl
