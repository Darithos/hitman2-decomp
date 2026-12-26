// FUN_005b3070 -- 0x005B3070 -- lower-case the ASCII letters of the C string held by a small string object, in place (RegisterZMsg, FUN_005b4400, FUN_005b4080, FUN_005b44a0:
// `lea ecx,[..] ; call`).
//
//   uint32_t __thiscall FUN_005b3070(void* this);     // plain RET, no stack argument; EAX = 0 on every path (`xor eax,eax` before each loop test and before the first scasb)
//
//   s = this->[0]; if (strlen(s) == 0) return 0;
//   i = 0;
//   do {
//       ch = s[i];                                       // s = the pointer read at the top of THIS iteration
//       if ((int8_t)ch >= 'A' && (int8_t)ch <= 'Z') s[i] = ch + 0x20;       // signed byte compares (jl / jg)
//       s = this->[0];  n = strlen(s);  ++i;             // the pointer is RE-READ and the length RE-COUNTED after every character (the stores may alias them)
//   } while (i < n);                                     // unsigned compare (jc)
//   return 0;
//
// Verified in the function lab (tests/lab/FUN_005b3070.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
uint32_t Len(const void* s) {
    uint32_t n = 0;
    while (h2::rd<uint8_t>(s, n) != 0u) ++n;
    return n;
}
} // namespace

uint32_t __fastcall FUN_005b3070(void* self, void* /*edx*/) {
    void* s = h2::rdp(self, 0);
    if (Len(s) == 0u) return 0u;
    uint32_t i = 0;
    uint32_t n;
    do {
        uint8_t ch = h2::rd<uint8_t>(s, i);
        const int8_t sc = static_cast<int8_t>(ch);
        if (sc >= 0x41 && sc <= 0x5A) {
            ch = static_cast<uint8_t>(ch + 0x20);
            h2::wr<uint8_t>(s, i, ch);
        }
        s = h2::rdp(self, 0);
        n = Len(s);
        ++i;
    } while (i < n);
    return 0u;
}

} // namespace h2::impl
