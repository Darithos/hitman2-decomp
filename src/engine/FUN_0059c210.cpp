// FUN_0059c210 -- 0x0059C210 -- set a (base, base+0x91, 0x40) triple from a base address; nothing happens for 0 (timeslicing.h).
//
//   uint32_t __thiscall FUN_0059c210(void* this, uint32_t base);      // RET 4
//
//   if (base != 0) { this[0] = base ; this[4] = base + 0x91 ; this[8] = 0x40 ; }
//   return ...                                                         // EAX = base + 0x91 when base != 0 (`add eax,0x91` is the last write), else 0 (= base)
// EAX is written in full on both paths. Callee of FUN_0059c1f0.
// Verified in the function lab (tests/lab/FUN_0059c210.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059c210(void* self, void* /*edx*/, uint32_t base) {
    if (base == 0) return base;
    h2::wr<uint32_t>(self, 0, base);
    const uint32_t end = base + 0x91u;
    h2::wr<uint32_t>(self, 4, end);
    h2::wr<uint32_t>(self, 8, 0x40u);
    return end;
}

} // namespace h2::impl
