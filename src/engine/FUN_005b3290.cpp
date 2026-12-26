// FUN_005b3290 -- 0x005B3290 -- (zstring.cpp) look a name up in a table of (name pointer, value) pairs: tbl[0], tbl[2], tbl[4], ... are C-string pointers (the list ends at a null name), the
// value of pair k is tbl[2k+1]. Returns the value of the first pair whose name equals the string a2 (byte-wise strcmp == 0), or 0.
//
//   uint32_t __stdcall FUN_005b3290(const uint32_t* tbl, const char* name);    // RET 8; ECX / EDX are NOT read (ECX is written by `mov cl,bl` before any read, EDX by `mov edx,[esp+0x18]`): a
//                                                                              // __stdcall free function. EAX = the value or 0 (`xor eax,eax`), written in full.
//
// The original compares two bytes per loop step (the second compare only after the first byte matched and was not NUL); the C++ loop reads in the same order. The `sbb eax,eax ; sbb eax,-1`
// result (1 - 2*CF, never 0) only distinguishes "differs" from "equal" here.
// Verified in the function lab (tests/lab/FUN_005b3290.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b3290(void* /*ecx*/, void* /*edx*/, const uint32_t* tbl, const char* name) {
    uint32_t i = 0;
    uint32_t cur = tbl[0];
    while (cur != 0) {
        const uint8_t* a = reinterpret_cast<const uint8_t*>(cur);
        const uint8_t* b = reinterpret_cast<const uint8_t*>(name);
        bool equal = false;
        for (;;) {
            const uint8_t x = a[0];
            if (x != b[0]) break;
            if (x == 0) { equal = true; break; }
            const uint8_t y = a[1];
            if (y != b[1]) break;
            a += 2;
            b += 2;
            if (y == 0) { equal = true; break; }
        }
        if (equal) return tbl[i + 1];
        cur = tbl[i + 2];
        i += 2;
    }
    return 0u;
}

} // namespace h2::impl
