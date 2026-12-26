// FUN_005ea3d0 -- 0x005EA3D0 -- vm_image_info.cpp: copy `n` bytes from src to dst one DWORD per round (each dword assembled from four byte loads, little-endian), rounding n UP to a multiple of 4
// (at least one round when n != 0).
//
//   uint32_t __stdcall FUN_005ea3d0(uint32_t* dst, const uint8_t* src, uint32_t n);   // RET 0xC; stack order: arg1 = dst (ECX), arg2 = src (EDX), arg3 = n (EDI)
//
//   if (n == 0) return <caller's EAX>;          // the path never writes EAX: `entryEax`
//   k = 0;  do { dst4k = src[4k] | src[4k+1] << 8 | src[4k+2] << 16 | src[4k+3] << 24;  ++k; } while (4 * k < n);   // unsigned `jc`; loads in the order +1, +3, +2, +0
//   return src + 2 + 4 * k;                     // EAX = the original's running source pointer (`lea eax,[edx+2]` ... `add eax,4`)
// EBX / ESI / EDI are saved and restored by the original. pad 0x005EA3ED(3 bytes: `lea ecx,[ecx]` alignment filler before the loop, executed once; skipped here). Convention from the asm: `ret 0xC`,
// ECX/EDX written before read (stdcall); `entryEax` as second parameter so the hook stub's EDX = caller EAX is seen. No direct caller was inspected.
// Verified in the function lab (tests/lab/FUN_005ea3d0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005ea3d0(void* /*ecx*/, uint32_t entryEax, uint32_t dstAddr, uint32_t srcAddr, uint32_t n) {
    if (n == 0u) return entryEax;
    volatile uint8_t* d = reinterpret_cast<volatile uint8_t*>(static_cast<uintptr_t>(dstAddr));
    volatile const uint8_t* s = reinterpret_cast<volatile const uint8_t*>(static_cast<uintptr_t>(srcAddr));
    uint32_t k = 0u;
    do {
        const uint32_t b1 = s[1];
        const uint32_t b3 = s[3];
        const uint32_t b2 = s[2];
        const uint32_t b0 = s[0];
        const uint32_t v = (((b3 << 8) | b2) << 8 | b1) << 8 | b0;
        *reinterpret_cast<volatile uint32_t*>(d) = v;
        d += 4;
        s += 4;
        k += 4u;
    } while (k < n);
    return srcAddr + 2u + k;
}

} // namespace h2::impl
