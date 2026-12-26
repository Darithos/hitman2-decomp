// FUN_0052f3d0 -- 0x0052F3D0 (briefingmenu.cpp; vtable-only, no direct caller found) -- when the string starts (case-insensitively) with the 4 characters at 0x0068CEB4, drop the 5th character.
//
//   uint32_t __stdcall FUN_0052f3d0(char* s);     // RET 4, ECX is never read (stdcall form); EAX = the compare result when it is non-zero, else 0 (all of EAX)
//
//   r = 0x00619100(s, 0x0068CEB4, 4);            // a case-insensitive length-limited compare (strnicmp): __cdecl, 3 arguments, plain RET, the caller does `add esp,0xC`; writes all of EAX
//   if (r != 0) return r;                        // JNZ straight to the epilogue: EAX = r
//   n = strlen(s + 5);                           // `or ecx,-1 ; repne scasb ; not ecx ; dec ecx`
//   copy n bytes from s + 5 to s + 4, forward (`rep movsd` of n/4 dwords, then `rep movsb` of n%4 bytes: the source is one byte ahead of the destination, so it behaves as a forward byte copy)
//   m = strlen(s);                               // the same scan on the shifted string
//   s[m - 1] = 0;                                // `mov [ecx+ebx-1],al` with AL = 0: the duplicated last character becomes the terminator
//   return 0;                                    // EAX was cleared by `xor eax,eax` before the second scan (scasb does not write EAX)
//
// Limits: when s is shorter than 4 characters and the compare still matched, s[m - 1] can be s[-1] (m = 0): written exactly like the original.
// Verified in the function lab (tests/lab/FUN_0052f3d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0052f3d0(void* /*ecx*/, void* /*edx*/, char* s) {
    const uint32_t r = h2::callCdecl<uint32_t>(0x00619100, s, static_cast<const char*>(h2::gaddr(0x0068CEB4)), 4u);
    if (r != 0u) return r;
    uint32_t n = 0;
    while (s[5 + n] != 0) ++n;
    for (uint32_t i = 0; i < n; ++i) s[4 + i] = s[5 + i];
    uint32_t m = 0;
    while (s[m] != 0) ++m;
    s[static_cast<int32_t>(m) - 1] = 0;
    return 0u;
}

} // namespace h2::impl
