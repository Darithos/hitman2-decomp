// FUN_00409800 -- 0x00409800 -- split a '+'-separated string in place: advance *pp to the next '+' (or the terminator), overwrite that '+' with 0, step past it and return the START of the piece.
//
//   char* __stdcall FUN_00409800(char** pp);                        // RET 4, ECX not read (callers: `lea eax,[esp+0xC] ; push eax ; mov ecx,x ; call`; they loop while EAX != 0)
//
//   s = *pp ; if (*s == 0 || *s == '0') return 0;                   // EAX = 0 (xor eax,eax)
//   if (*s != 0) { do { q = *pp; if (*q == '+') break; *pp = q + 1; } while (*(q + 1) != 0); }
//   q = *pp ; if (*q != '+') return s ;                             // last piece: *pp stays at the terminator
//   *q = 0 ; ++*pp ; return s ;                                     // EAX = s in both of the last two returns
// Every pointer value is re-read from *pp where the original re-reads it (`mov edx,[ecx]`), and written back where it writes (a string inside *pp's own block is therefore safe).
// Verified in the function lab (tests/lab/FUN_00409800.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00409800(void* /*ecx*/, void* /*edx*/, void* pp) {
    const uint32_t s = h2::rd<uint32_t>(pp, 0);
    const uint8_t first = h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(s)), 0);
    if (first == 0u || first == 0x30u) return 0u;
    if (h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(s)), 0) != 0u) {
        for (;;) {
            uint32_t q = h2::rd<uint32_t>(pp, 0);
            if (h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(q)), 0) == 0x2Bu) break;
            ++q;
            h2::wr<uint32_t>(pp, 0, q);
            if (h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(q)), 0) == 0u) break;
        }
    }
    const uint32_t q = h2::rd<uint32_t>(pp, 0);
    if (h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(q)), 0) != 0x2Bu) return s;
    h2::wr<uint8_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(q)), 0, 0);
    h2::wr<uint32_t>(pp, 0, h2::rd<uint32_t>(pp, 0) + 1u);
    return s;
}

} // namespace h2::impl
