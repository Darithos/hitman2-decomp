// FUN_005b2340 -- 0x005B2340 -- case-insensitive compare of two ASCII characters passed in CL and DL (a register convention: ECX and EDX are inputs, no stack argument).
//
//   uint32_t __fastcall FUN_005b2340(uint32_t ecx /*CL = a*/, uint32_t edx /*DL = b*/);     // plain RET; EAX = 0 or 1, all of EAX (`xor eax,eax ; cmp cl,dl ; setz al`)
//
//   if ((int8_t)a >= 'A' && (int8_t)a <= 'Z') a += 0x20;           // `cmp cl,0x41 ; jl` / `cmp cl,0x5a ; jg`: SIGNED byte compares (bytes 0x80..0xFF are negative and never lowered)
//   same for b (DL);
//   return a == b;
//
// Only the low bytes of ECX and EDX are read (callers: FUN_005dde70, FUN_005e0f50, FUN_005d64d0 ...: `mov dl,[ebx] ; mov cl,[esi] ; call`, then `test al,al`; the upper bytes of ECX/EDX
// are junk there). The original also changes CL and DL; callers reload both before every call. Verified in the function lab (tests/lab/FUN_005b2340.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005b2340(uint32_t ecx, uint32_t edx) {
    int8_t a = static_cast<int8_t>(ecx & 0xFFu);
    int8_t b = static_cast<int8_t>(edx & 0xFFu);
    if (a >= 0x41 && a <= 0x5A) a = static_cast<int8_t>(a + 0x20);
    if (b >= 0x41 && b <= 0x5A) b = static_cast<int8_t>(b + 0x20);
    return a == b ? 1u : 0u;
}

} // namespace h2::impl
