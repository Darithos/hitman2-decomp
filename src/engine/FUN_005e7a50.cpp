// FUN_005e7a50 -- 0x005E7A50 -- SDL engine: set a (begin, end) pair from (start, length): [this+4] = a ; [this+8] = a + b ; returns a + b.
//
//   uint32_t __thiscall FUN_005e7a50(void* this, uint32_t a, uint32_t b);     // RET 8; callers 0x005E7369 (`push 0 ; push 0 ; lea ecx,[esi+0x88] ; call`), 0x005E8F29, 0x005E8F4C
//
// EAX at the RET = a + b (`add eax,edx` is the last write; all of EAX). Verified in the function lab (tests/lab/FUN_005e7a50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e7a50(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    h2::wr<uint32_t>(self, 4, a);
    const uint32_t e = a + b;
    h2::wr<uint32_t>(self, 8, e);
    return e;
}

} // namespace h2::impl
