// FUN_005b2020 -- 0x005B2020 -- ccom.cpp: case-insensitive wildcard match of the name (ECX) against the pattern (EDX); '*' matches any run of characters. Returns 0 on a match, -1 / 1 / the compare result otherwise.
//
//   int __fastcall FUN_005b2020(const char* name /*ecx_in*/, const char* pattern /*edx_in*/);   // TRUE register convention: ECX = name, EDX = pattern, plain RET, no stack argument (callers 0x004C7F..: register inputs, see the call sites)
//
//   if (!*pattern) return 0;
//   do {
//       if (*pattern == '*') {
//           pattern++;   p = strchr(pattern, '*')  [0x005A0ED0, cdecl (s, c)]
//           if (!p) {                                                                   // the last segment: match the tail of the name
//               if (strlen(name) < strlen(pattern)) return 1;
//               return strcmpi(name + strlen(name) - strlen(pattern), pattern)         [0x00619070, cdecl (a, b)]
//           }
//           L = p - pattern;   if (L == 0) return 0;                                    // "**"
//           n = strlen(name) - L;  if (n < 0) return -1;   n++;                         // number of start positions
//           for (i = 0; i != n; ++i, ++name) if (strncmpi(pattern, name, L) == 0) { pattern = p; goto next }     [0x00619100, cdecl (a, b, n)]
//           return -1;
//       } else {
//           p = strchr(pattern, '*');   if (!p) return strcmpi(pattern, name);          // no wildcard left: whole compare
//           L = p - pattern;   if (strncmpi(pattern, name, L) != 0) return -1;   name += L;   pattern = p;
//       }
//   next: } while (*pattern);
//   return 0;
//
// EAX AT THE RET: every path writes all of EAX: 0 / -1 / 1 (xor / or / mov) or the full result of a cdecl compare callee.
// Direct calls (all cdecl, caller pops, none reads ECX / EDX): 0x005A0ED0 x2, 0x00619100 x2, 0x00619070 x2 via h2::callCdecl; the original keeps the name in EBX and the pattern in ESI across them (so ECX / EDX are dead after entry).
// The `repne scasb` strlen loops are C++ loops (DF clear). The dead `jz` after `inc ecx` (start-position count is never 0 after the sign test) is kept as a plain test.
// Verified in the function lab (tests/lab/FUN_005b2020.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t FUN_005b2020_len(const char* s) { uint32_t n = 0; while (s[n] != 0) ++n; return n; }
inline const char* FUN_005b2020_chr(const char* s) {
    return reinterpret_cast<const char*>(static_cast<uintptr_t>(h2::callCdecl<uint32_t>(0x005A0ED0, s, 0x2A)));
}
}

uint32_t __fastcall FUN_005b2020(const char* name /*ecx_in*/, const char* pattern /*edx_in*/) {
    if (*pattern == 0) return 0u;
    for (;;) {
        if (*pattern == '*') {
            ++pattern;
            const char* const p = FUN_005b2020_chr(pattern);
            if (p == nullptr) {
                const uint32_t lp = FUN_005b2020_len(pattern);
                const uint32_t ln = FUN_005b2020_len(name);
                if (ln < lp) return 1u;
                const char* const tail = name + (ln - lp);
                return h2::callCdecl<uint32_t>(0x00619070, tail, pattern);
            }
            const uint32_t seg = static_cast<uint32_t>(p - pattern);
            if (seg == 0) return 0u;
            const int32_t n0 = static_cast<int32_t>(FUN_005b2020_len(name) - seg);
            if (n0 < 0) return 0xFFFFFFFFu;
            const uint32_t n = static_cast<uint32_t>(n0) + 1u;
            if (n == 0) return 0xFFFFFFFFu;
            uint32_t i = 0;
            for (;;) {
                if (h2::callCdecl<uint32_t>(0x00619100, pattern, name, seg) == 0) { pattern = p; break; }
                ++name;
                ++i;
                if (i == n) return 0xFFFFFFFFu;
            }
        } else {
            const char* const p = FUN_005b2020_chr(pattern);
            if (p == nullptr) return h2::callCdecl<uint32_t>(0x00619070, pattern, name);
            const uint32_t seg = static_cast<uint32_t>(p - pattern);
            if (h2::callCdecl<uint32_t>(0x00619100, pattern, name, seg) != 0) return 0xFFFFFFFFu;
            name += seg;
            pattern = p;
        }
        if (*pattern == 0) return 0u;
    }
}

} // namespace h2::impl
