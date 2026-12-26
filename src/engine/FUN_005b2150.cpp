// FUN_005b2150 -- 0x005B2150 -- ccom.cpp: case-insensitive "ends with" test of two NUL-terminated strings.
//
//   uint32_t __fastcall FUN_005b2150(const char* s1 /*ECX*/, const char* s2 /*EDX*/);   // TRUE REGISTER CONVENTION (ECX and EDX are both inputs), no stack argument, plain RET
//
//   n1 = strlen(s1) ; n2 = strlen(s2) ;
//   if (n1 < n2) return 1 ;
//   return __strcmpi(s1 + n1 - n2, s2) ;        // 0x00619070, __cdecl, 2 stack args (caller does add esp,8); full EAX on every path (movsx / sbb sbb / 0xFF paths)
//
// The original uses `repne scasb` for the two strlen calls (4 scans); the result of the string scans is the same, EAX is the strcmpi result or the constant 1.
// Verified in the function lab (tests/lab/FUN_005b2150.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b2150(const char* s1, const char* s2) {
    uint32_t n1 = 0;
    while (s1[n1] != 0) ++n1;
    uint32_t n2 = 0;
    while (s2[n2] != 0) ++n2;
    if (n1 < n2) return 1u;
    return h2::callCdecl<uint32_t>(0x00619070, s1 + n1 - n2, s2);
}

} // namespace h2::impl
