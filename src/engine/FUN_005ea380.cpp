// FUN_005ea380 -- 0x005EA380 -- vm_image_info.cpp: copy `n` bytes from src to dst four bytes per round (byte by byte, in order), rounding n UP to a multiple of 4 (at least one round when n != 0).
//
//   uint32_t __stdcall FUN_005ea380(uint8_t* dst, const uint8_t* src, uint32_t n);   // RET 0xC, ECX/EDX are NOT inputs (both are loaded from the stack), no stack argument is kept
//
//   if (n == 0) return <caller's EAX>;          // the path never writes EAX: `entryEax`
//   k = 0;  do { dst[4k..4k+3] = src[4k..4k+3] (one byte at a time, ascending); ++k; } while (4 * k < n);     // unsigned `jc`
//   return dst + 1 + 4 * k;                     // EAX = the original's running pointer (`lea eax,[edx+1]` ... `add eax,4`)
// EAX: bytes are copied one at a time like the original (volatile accesses keep the overlapping-buffer behaviour: dst may lie inside src).
// pad 0x005EA39D(3 bytes: `lea ecx,[ecx]` alignment filler before the loop, executed once; skipped here). Convention from the asm: `ret 0xC`, EDX/ECX are written before being read (stdcall); the
// reimplementation is `__fastcall(void* ecx, uint32_t entryEax, ...)` so the hook stub's EDX = caller EAX reaches `entryEax`. No direct caller was inspected.
// Verified in the function lab (tests/lab/FUN_005ea380.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005ea380(void* /*ecx*/, uint32_t entryEax, uint32_t dstAddr, uint32_t srcAddr, uint32_t n) {
    if (n == 0u) return entryEax;
    volatile uint8_t* d = reinterpret_cast<volatile uint8_t*>(static_cast<uintptr_t>(dstAddr));
    volatile const uint8_t* s = reinterpret_cast<volatile const uint8_t*>(static_cast<uintptr_t>(srcAddr));
    uint32_t k = 0u;
    do {
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
        d += 4;
        s += 4;
        k += 4u;
    } while (k < n);
    return dstAddr + 1u + k;
}

} // namespace h2::impl
