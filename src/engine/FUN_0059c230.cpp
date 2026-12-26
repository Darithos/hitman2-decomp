
// FUN_0059c230 -- 0x0059C230 -- timeslicing.h: gathers `n` bits of a bit array into one value. For k = n-1 down to 0 the bit number is idx = base + 64*k (signed); the word is bits[idx >> 5]
// (arithmetic shift, dword elements) and the bit tested is 1 << (idx & 31); the result is shifted left by one before every test and gets bit 0 set when the bit is set, so the first
// tested bit (k = n-1) ends up the most significant one. n <= 0 (signed `dec ecx ; test ecx,ecx ; jl`) returns 0 without touching memory.
//
//   uint32_t __stdcall FUN_0059c230(const uint32_t* bits, int32_t base, int32_t n);   // RET 12: no ECX/EDX read (ECX is loaded from [esp+0xC] first), so a stdcall free function
//   EAX AT THE RET: the accumulated value in full (xor eax,eax at the start; shl/or only).
// Convention from the asm (no ECX or EDX input, RET 0xC, no direct caller checked).
// Verified in the function lab (tests/lab/FUN_0059c230.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059c230(void* /*ecx*/, void* /*edx*/, const void* bits, int32_t base, int32_t n) {
    uint32_t r = 0;
    const int32_t k = n - 1;
    if (k < 0) return 0;
    uint32_t idx = (static_cast<uint32_t>(k) << 6) + static_cast<uint32_t>(base);
    uint32_t cnt = static_cast<uint32_t>(k) + 1;
    do {
        const uint32_t bit = 1u << (idx & 0x1F);
        const int32_t w = static_cast<int32_t>(idx) >> 5;
        const uint32_t v = h2::rd<uint32_t>(bits, static_cast<uintptr_t>(static_cast<int32_t>(w * 4)));
        r <<= 1;
        if (v & bit) r |= 1;
        idx -= 0x40;
        --cnt;
    } while (cnt != 0);
    return r;
}

} // namespace h2::impl
