// FUN_004c4330 -- 0x004C4330 -- swaps n bytes between the buffers a (ECX) and b (EDX) with the three-XOR trick, a dword at a time for n/4 dwords and then byte by byte for the n%4 rest:
//   t = b ^ a ; a = t ; b = b ^ t ; a = a ^ b      (each as the original does it, with the memory re-read order below, so overlapping buffers behave like the original)
//
//   uint32_t FUN_004c4330(void* a /*ECX*/, void* b /*EDX*/, uint32_t n /*stack*/);   // TRUE register convention (ECX and EDX are inputs), RET 4 (caller 0x004C440F: ... push 0x28 ; call)
//   EAX at the RET: a + n in every case (the pointer register that walks `a`: advanced by 4 per dword and 1 per tail byte; n == 0 -> a). The original saves/restores EBX, ESI, EDI.
//
//   per dword: edx = [b]; ebx = [a] ^ edx; [a] = ebx; edx = ebx; ebx = [b] ^ edx; [b] = ebx; edx = ebx; [a] ^= edx;   (the 2nd read of b and the 3rd read of a are real re-reads)
//   per byte:  the same with 8-bit accesses.
//
// pad 004C436C (4 bytes `lea esp,[esp]`, executed in the original; not reproduced in C++). Declared __fastcall(ECX, EDX, n) (rule: ECX / EDX inputs). No SEH, no globals, no calls.
// Verified in the function lab (tests/lab/FUN_004c4330.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004c4330(void* a, void* b, uint32_t n) {
    uint8_t* pa = static_cast<uint8_t*>(a);
    uint8_t* pb = static_cast<uint8_t*>(b);
    for (uint32_t i = n >> 2; i != 0; --i) {
        uint32_t d = h2::rd<uint32_t>(pb, 0);
        uint32_t t = h2::rd<uint32_t>(pa, 0) ^ d;
        h2::wr<uint32_t>(pa, 0, t);
        d = t;
        t = h2::rd<uint32_t>(pb, 0) ^ d;
        h2::wr<uint32_t>(pb, 0, t);
        d = t;
        h2::wr<uint32_t>(pa, 0, h2::rd<uint32_t>(pa, 0) ^ d);
        pa += 4;
        pb += 4;
    }
    for (uint32_t i = n & 3; i != 0; --i) {
        uint8_t d = h2::rd<uint8_t>(pb, 0);
        uint8_t t = h2::rd<uint8_t>(pa, 0) ^ d;
        h2::wr<uint8_t>(pa, 0, t);
        d = t;
        t = h2::rd<uint8_t>(pb, 0) ^ d;
        h2::wr<uint8_t>(pb, 0, t);
        d = t;
        h2::wr<uint8_t>(pa, 0, static_cast<uint8_t>(h2::rd<uint8_t>(pa, 0) ^ d));
        pa += 1;
        pb += 1;
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pa));
}

} // namespace h2::impl
