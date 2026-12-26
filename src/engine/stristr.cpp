// stristr -- 0x005B22E0 -- zstring.cpp: find the first occurrence of `needle` in `hay` using the case-insensitive prefix compare 0x00619100 (a cdecl strnicmp/memicmp-like helper:
// `push n ; push needle ; push p ; call ; add esp,0xC`, returns 0 on a match), returning a pointer into `hay` or 0.
//
//   const char* __fastcall stristr(const char* hay /*ECX*/, const char* needle /*EDX*/);   // TRUE register convention: ECX = hay, EDX = needle (read before written), no stack argument, plain RET
//                                                                                          // (callers e.g. 0x004237AD: `mov edx,0x684A10 ; mov ecx,eax ; call 0x005B22E0 ; test eax,eax`)
//
//   nlen = strlen(needle);  hlen = strlen(hay);               // `repne scasb` twice
//   if (hlen < nlen) return 0;                                // SIGNED `jl`
//   last = hay + (hlen - nlen);
//   for (p = hay; p <= last; ++p)                             // unsigned `ja` / `jbe`
//       if (cmp(p, needle, nlen) == 0) return p;              // cdecl, 3 stack arguments, result tested as a full EAX
//   return 0;
//
// EAX = the match pointer or 0 (`xor eax,eax` / `mov eax,esi`): all of EAX is written on both paths.
// The original has `mov edi,edi` (2 bytes) at 0x005B230E before the loop label, executed on the fall-through: pad 005B22E0@005B230E (2 bytes, executed).
// Verified in the function lab (tests/lab/stristr.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall stristr(const char* hay, const char* needle) {
    const int32_t nlen = static_cast<int32_t>(std::strlen(needle));
    const int32_t hlen = static_cast<int32_t>(std::strlen(hay));
    if (hlen < nlen) return 0u;
    const uintptr_t last = reinterpret_cast<uintptr_t>(hay) + static_cast<uint32_t>(hlen - nlen);
    uintptr_t p = reinterpret_cast<uintptr_t>(hay);
    if (p > last) return 0u;
    do {
        if (h2::callCdecl<uint32_t>(0x00619100, p, reinterpret_cast<uintptr_t>(needle), static_cast<uint32_t>(nlen)) == 0u)
            return static_cast<uint32_t>(p);
        ++p;
    } while (p <= last);
    return 0u;
}

} // namespace h2::impl
