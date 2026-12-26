// FUN_00429a00 -- 0x00429A00 -- geombuffer.cpp (module guess; census r1225, no Ghidra function). Referenced only as a table slot (tables 0x0063F598 / 0x0063F5F8,
// data dword 0x0063F60C): no direct caller. Marks a range of child records and the argument record with flag bit 24 (+0x3C |= 0x01000000):
// r = this->0x00429AA0([this+0x39], [p+0x6C]); n = HIWORD(r) + LOWORD(r); for i in 0..n-1: [[this+0x39]][i]+0x3C |= 0x01000000; then [p+0x3C] |= 0x01000000.
//
//   uint32_t __thiscall FUN_00429a00(void* this, void* p);     // RET 4; ECX read first (`mov esi,ecx` before any write; ECX is also handed on to 0x00429AA0)
//
// 0x00429AA0: __thiscall, RET 8 (two dwords, read from its bytes), ECX = this unchanged. Its EAX is consumed (split into two words), never returned.
// The pointer table [this+0x39] (unaligned field) is RE-READ on every loop pass, like the original (a record store may alias it).
// EAX AT THE RET: the loop counter = n (0 when n == 0: `mov eax,0` before the `je`); all of EAX defined.
// pad 0x00429A29 (7 bytes `lea esp,[esp]`, executed once on the n != 0 path) is not reproduced (C++ body).
// Verified in the function lab (tests/lab/FUN_00429a00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00429a00(void* self, void* /*edx*/, void* p) {
    const uint32_t key = h2::rd<uint32_t>(p, 0x6C);
    const uint32_t tbl = h2::rd<uint32_t>(self, 0x39);
    const uint32_t r = h2::callThis<uint32_t>(0x00429AA0, self, tbl, key);
    const uint32_t n = (r >> 16) + (r & 0xFFFFu);
    uint32_t i = 0;
    if (n != 0) {
        do {
            const void* const t = h2::rdp(self, 0x39);      // re-read each pass (the store below may alias it)
            void* const e = h2::rdp(t, 4 * i);
            const uint32_t v = h2::rd<uint32_t>(e, 0x3C) | 0x01000000u;
            ++i;
            h2::wr<uint32_t>(e, 0x3C, v);
        } while (i < n);
    }
    h2::wr<uint32_t>(p, 0x3C, h2::rd<uint32_t>(p, 0x3C) | 0x01000000u);
    return i;
}

} // namespace h2::impl
