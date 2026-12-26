// FUN_00429830 -- 0x00429830 -- geombuffer.cpp: merge two sorted runs of unsigned dwords into an output buffer (std::merge on uint32_t).
//
//   uint32_t __fastcall FUN_00429830(uint32_t* out /*ECX*/, uint32_t* first /*EDX*/, uint32_t n1, uint32_t* second, uint32_t n2);   // TRUE REGISTER CONVENTION: ECX = out and EDX = first run
//   // are inputs (`lea edi,[edx+eax*4]` / `mov [ecx],eax`), three stack arguments, `RET 0xC`; the only caller (0x004296A1 inside 0x00429600) not read: convention from the asm.
//
//   e1 = first + n1 ; e2 = second + n2 ;
//   while (first != e1 && second != e2) { if (*first > *second) *out++ = *second++ ; else *out++ = *first++ ; }      // unsigned `ja`: ties take the FIRST run
//   while (first != e1) *out++ = *first++ ;
//   while (second != e2) *out++ = *second++ ;
//   return e2 ;                                                                                                       // EAX = second + n2 (`mov eax,[esp+0x18]` before the last test), all paths
//
// The original keeps its two continue-flags in a stack slot of its own argument area (`setnz byte ptr [esp+0x14]`); not observable. Padding inside the size: pad 0042985A(6 bytes,
// `lea ebx,[ebx]`, executed) and pad 0042989A(6 bytes, executed), not reproduced. Pointers wrap in 32 bits like the original's lea arithmetic.
// Verified in the function lab (tests/lab/FUN_00429830.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00429830(uint32_t out /*ecx_in*/, uint32_t a /*edx_in*/, uint32_t n1, uint32_t second, uint32_t n2) {
    uint32_t b = second;
    const uint32_t e1 = a + n1 * 4u;
    const uint32_t e2 = b + n2 * 4u;
    bool more1 = (e1 != a);
    bool more2 = (e2 != b);
    while (more1 && more2) {
        const uint32_t va = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), 0);
        const uint32_t vb = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(b)), 0);
        if (va > vb) {
            h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(out)), 0, vb);
            b += 4u;
            out += 4u;
            more2 = (e2 != b);
        } else {
            h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(out)), 0, va);
            a += 4u;
            out += 4u;
            more1 = (e1 != a);
        }
    }
    while (a != e1) {
        h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(out)), 0, h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), 0));
        a += 4u;
        out += 4u;
    }
    while (b != e2) {
        h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(out)), 0, h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(b)), 0));
        b += 4u;
        out += 4u;
    }
    return e2;
}

} // namespace h2::impl
