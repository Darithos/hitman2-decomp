// FUN_005d67f0 -- 0x005D67F0 -- forward byte copy of [first, last) to dest; returns the end of the destination (an inlined STL copy with a register convention).
//
//   uint32_t __fastcall FUN_005d67f0(uint32_t first /*ECX*/, uint32_t last /*EDX*/, uint32_t dest);   // RET 4: ECX and EDX are INPUTS (a true register convention), one stack argument
//
//   n = (int32_t)(last - first);                 // `sub edx,ecx ; test edx,edx ; jle ret`
//   if (n <= 0) return dest;                     // EAX = [esp+4] = dest, nothing copied
//   for (i = 0; i < n; ++i) dest[i] = first[i];  // strictly forward, one byte at a time (`mov dl,[ecx+eax] ; mov [eax],dl ; inc eax ; dec esi ; jnz`): overlapping ranges copy like the original
//   return dest + n;                             // EAX = the incremented destination pointer
//
// ESI is saved and restored; ECX / EDX leave the function changed (callers reload everything after the call: checked in all nine callers, so their exit values are not reproduced).
// The loop uses volatile accesses so the compiler cannot turn it into memcpy/memmove (an overlapping copy must repeat the pattern like the original).
// Verified in the function lab (tests/lab/FUN_005d67f0.cpp, including overlapping source/destination in both directions). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005d67f0(uint32_t first, uint32_t last, uint32_t dest) {
    const int32_t n = static_cast<int32_t>(last - first);
    if (n <= 0) return dest;
    volatile const uint8_t* s = reinterpret_cast<volatile const uint8_t*>(static_cast<uintptr_t>(first));
    volatile uint8_t* d = reinterpret_cast<volatile uint8_t*>(static_cast<uintptr_t>(dest));
    for (int32_t i = n; i != 0; --i) {
        const uint8_t b = *s;
        *d = b;
        ++s;
        ++d;
    }
    return dest + static_cast<uint32_t>(n);
}

} // namespace h2::impl
