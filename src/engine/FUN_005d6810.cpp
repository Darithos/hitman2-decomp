// FUN_005d6810 -- 0x005D6810 -- the same forward byte copy as FUN_005d67f0 with a different call shape: copy [first, last) to dest, return dest + n.
//
//   uint32_t __fastcall FUN_005d6810(uint32_t first /*ECX*/, uint32_t last /*EDX*/, uint32_t dest, uint32_t /*unused*/, uint32_t /*unused*/);   // RET 0x0C: ECX, EDX inputs + THREE stack dwords
//
//   n = (int32_t)(last - first);                 // `sub edx,ecx ; test edx,edx ; jle ret`
//   if (n <= 0) return dest;                     // EAX = [esp+4]
//   for (i = 0; i < n; ++i) dest[i] = first[i];  // strictly forward, byte by byte (`mov dl,[ecx] ; inc ecx ; mov [eax],dl ; inc eax ; dec esi ; jnz`)
//   return dest + n;
//
// Only the first stack dword (dest) is read; the callers (0x005D6441, 0x005DDE04, 0x005DDE2F, 0x005E5CCA) push `0`, a value and dest, and the callee pops all three (RET 0x0C).
// ESI is saved/restored; ECX / EDX exit values are not reproduced (callers reload them: checked in all four). Volatile byte loop: no memcpy/memmove.
// Verified in the function lab (tests/lab/FUN_005d6810.cpp, overlap cases in both directions). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005d6810(uint32_t first, uint32_t last, uint32_t dest, uint32_t /*unused1*/, uint32_t /*unused2*/) {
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
