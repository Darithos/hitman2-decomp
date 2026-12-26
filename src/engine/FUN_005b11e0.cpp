// FUN_005b11e0 -- 0x005B11E0 -- ccom.cpp: longest-match lookup of a string in the 18-entry table at 0x006997D4 (stride 0x14): returns the address of the best entry (0x006997D0 + 0x14 * i), or 0.
//
//   uint32_t __stdcall FUN_005b11e0(const uint8_t* s);    // RET 4, no ECX use (the leading `push ecx` only reserves one stack slot)
//
//   if (s == 0) return 0;
//   best = -1; bestLen = 0;
//   for (i = 0; i < 18; i++) {                         // e = 0x006997D4 + 0x14 * i (EDI), the loop ends when e reaches 0x0069993C
//       len = [e]; k = 0;
//       if (len != 0) { p = e - 1; while (s[k] == *p) { k++; p--; if (k == len) break; } }      // entry text is stored BACKWARDS below the length dword
//       if (k == len && bestLen < (int)k) { best = i; bestLen = k; }                               // signed `jge` skips; len == 0 never wins
//   }
//   return best == -1 ? 0 : 0x006997D0 + 0x14 * best;   (`lea eax,[ecx+ecx*4]; lea eax,[eax*4+0x6997D0]`)
//
// Globals: the table 0x006997D0..0x0069993C is read (byte / dword reads) through h2::g; it is declared by the lab test (the static scan lists only an address-of immediate).
// pad 005B11FD(3), 005B120B(1), 005B120C(4): alignment filler of the loop (lea ecx,[ecx] / nop / lea esp,[esp]) is SKIPPED here (not reproduced).
// Verified in the function lab (tests/lab/FUN_005b11e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b11e0(void* /*ecx*/, void* /*edx*/, const uint8_t* s) {
    if (s == nullptr) return 0u;
    int32_t best = -1;
    int32_t bestLen = 0;
    for (int32_t i = 0; i < 18; ++i) {
        const uint32_t e = 0x006997D4u + 0x14u * static_cast<uint32_t>(i);
        const uint32_t len = h2::g<uint32_t>(e);
        uint32_t k = 0u;
        if (len != 0u) {
            uint32_t p = e - 1u;
            for (;;) {
                if (s[k] != h2::g<uint8_t>(p)) break;
                ++k;
                --p;
                if (k == len) break;
            }
        }
        if (k == len && bestLen < static_cast<int32_t>(k)) {
            best = i;
            bestLen = static_cast<int32_t>(k);
        }
    }
    if (best == -1) return 0u;
    return 0x006997D0u + 0x14u * static_cast<uint32_t>(best);
}

} // namespace h2::impl
