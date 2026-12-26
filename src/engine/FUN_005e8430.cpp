// FUN_005e8430 -- 0x005E8430 -- set a cursor: [this] = [p], [this+4] = p + 4; returns p + 4.
//
//   uint32_t __thiscall FUN_005e8430(void* this, uint32_t* p);      // RET 4; EAX = p + 4 (`add eax,4`, all of EAX)
//
//   edx = [p];  eax = p + 4;  [this] = edx;  [this+4] = eax;  return eax;
// Verified in the function lab (tests/lab/FUN_005e8430.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall FUN_005e8430(void* self, void* /*edx*/, void* p) {
    const uint32_t edx = rd<uint32_t>(p, 0);
    const uint32_t eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)) + 4u;
    wr<uint32_t>(self, 0, edx);
    wr<uint32_t>(self, 4, eax);
    return eax;
}

} // namespace h2::impl
