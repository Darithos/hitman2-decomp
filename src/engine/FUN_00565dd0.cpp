// FUN_00565dd0 -- 0x00565DD0 -- (boid_if.cpp) copy the dwords in [ECX, EDX) to the buffer at the stack argument, forward, one dword at a time (a std::copy of dwords); returns the end of the destination.
//
//   uint32_t __fastcall FUN_00565dd0(uint32_t first /*ECX*/, uint32_t last /*EDX*/, uint32_t dest);        // RET 4: ECX and EDX are both INPUTS (true register convention), EAX = dest + 4*n
//
//   n = (int32)(last - first) >> 2;                       // `sub edx,ecx ; sar edx,2` (arithmetic shift, signed)
//   while (n > 0) { *dest++ = *first++; --n; }            // `mov esi,[ecx+eax] ; mov [eax],esi ; add eax,4 ; dec edx ; jnz` (a forward copy: an overlapping source behaves like the original)
//   return dest;                                          // EAX = the advanced destination pointer (= dest when n <= 0; all of EAX, loaded from [esp+4] first thing)
//
// ESI is saved and restored by the original (callee-saved). Verified in the function lab (tests/lab/FUN_00565dd0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_00565dd0(uint32_t first, uint32_t last, uint32_t dest) {
    int32_t n = static_cast<int32_t>(last - first) >> 2;
    volatile uint32_t* s = reinterpret_cast<volatile uint32_t*>(static_cast<uintptr_t>(first));
    volatile uint32_t* d = reinterpret_cast<volatile uint32_t*>(static_cast<uintptr_t>(dest));
    uint32_t out = dest;
    while (n > 0) {
        *d = *s;
        ++d;
        ++s;
        out += 4u;
        --n;
    }
    return out;
}

} // namespace h2::impl
