// FUN_00415650 -- 0x00415650 -- skip the leading white space of `src` and copy the rest (up to its NUL) to `dst`; returns the end of src. A register-argument string helper (ECX = dst, EDX = src).
//
//   char* __fastcall FUN_00415650(char* dst /*ECX*/, char* src /*EDX*/);       // no stack argument, plain RET; EAX = src advanced to its terminating NUL (full EAX)
//
// while (isspace_(*src)) ++src;                // 0x00415630 on *src, then on src[1] with the pointer incremented; stops at the first non-space (a NUL is never white space)
// while (*src) *dst++ = *src++;                // copy, byte by byte, up to but not including the NUL
// *dst = 0;
// return src;                                  // MOV EAX,EDX
//
// Convention (register arguments ECX and EDX, one caller 0x004155BB does `mov edx,eax ; mov ecx,esi ; call`): __fastcall(dst, src), the `edx` parameter is a REAL input here.
// 0x00415630 (the white-space test) is called with the character in CL (ECX = (dst & ~0xFF) | ch in the original: only CL is read) through h2::callThis; only AL of its result is
// tested and it preserves EDX. The original clobbers ECX/EDX and saves ESI only; the compiled version is free to use other registers.
// The loop does not check for a NUL before the second white-space test: a NUL is not white space (the real 0x00415630), so the skipping stops there.
// Verified in the function lab (tests/lab/FUN_00415650.cpp) with 0x00415630 mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00415650(uint8_t* dst, uint8_t* src) {
    uint32_t ch = *src;
    uint32_t r = h2::callThis<uint32_t>(0x00415630, reinterpret_cast<const void*>(static_cast<uintptr_t>(ch)));
    if ((r & 0xFFu) != 0u) {
        for (;;) {
            ch = src[1];
            ++src;
            r = h2::callThis<uint32_t>(0x00415630, reinterpret_cast<const void*>(static_cast<uintptr_t>(ch)));
            if ((r & 0xFFu) == 0u) break;
        }
    }
    uint32_t al = *src;
    if (al != 0u) {
        do {
            *dst = static_cast<uint8_t>(al);
            al = src[1];
            ++dst;
            ++src;
        } while (al != 0u);
    }
    *dst = 0;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(src));
}

} // namespace h2::impl
