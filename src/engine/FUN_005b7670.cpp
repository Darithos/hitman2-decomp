// FUN_005b7670 -- 0x005B7670 -- iozip.cpp (module guess): a qsort comparator over string pointers: compares *a and *b over the length of the shorter
// one with strncmp 0x005A9740 (__cdecl (s1, s2, n), plain RET, the caller pops 3; writes all of EAX on every path: `mov eax,ecx` before its RET).
// Census r1225 (no Ghidra function); referenced only as an immediate: `push 0x005B7670` at 0x005B80B6, followed by `push 4` (element size) = a qsort call.
//
//   int __cdecl FUN_005b7670(const char** a, const char** b);   // plain RET, the caller pops; ECX / EDX are written before any use
//
//   s = *b ; d = *a ; n = strlen(strlen(d) < strlen(s) ? d : s) ; return strncmp(d, s, n)
//   (the original measures s, then d, then the shorter one again with `repne scasb`; the third count equals the smaller of the two.)
// EAX AT THE RET: strncmp's result (all 32 bits).
// Verified in the function lab (tests/lab/FUN_005b7670.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_005b7670(const char** a, const char** b) {
    const char* const d = *a;
    const char* const s = *b;
    const uint32_t ls = (uint32_t)std::strlen(s);
    const uint32_t ld = (uint32_t)std::strlen(d);
    const char* const shorter = (ld < ls) ? d : s;
    const uint32_t n = (uint32_t)std::strlen(shorter);
    return h2::callCdecl<uint32_t>(0x005A9740, d, s, n);
}

} // namespace h2::impl
