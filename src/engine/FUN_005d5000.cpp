// FUN_005d5000 -- 0x005D5000 -- copy the range [begin, end) to dest and return the end of the copy: `n = end - begin; memcpy(dest, begin, n); return dest + n`.
//
//   uint32_t __fastcall(begin /*ECX*/, end /*EDX*/, dest /*stack*/);   // TRUE REGISTER CONVENTION: ECX and EDX are both inputs (`mov esi,edx ; sub esi,ecx`), one stack argument, `RET 4`
//
//   caller 0x005D4E4C..0x005D4E5A: `mov eax,[esp+0x10] ; push eax ; mov edx,esi ; mov ecx,ebp ; call 0x005D5000` (dest pushed, end in EDX, begin in ECX); 9 more call sites of the same shape.
//   n      = end - begin                                    ; ESI, kept across the call (never re-read)
//   0x005A1EF0(dest, begin, n)                              ; the CRT memcpy/memmove (__cdecl: `push esi ; push ecx ; push edi ; call ; add esp,12`); its result is dead
//   return n + dest                                         ; `lea eax,[esi+edi]`, all of EAX (wraps like the original)
//
// Verified in the function lab (tests/lab/FUN_005d5000.cpp; memcpy mocked: only its three arguments are compared). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d5000(uint32_t begin, uint32_t end, uint32_t dest) {
    const uint32_t n = end - begin;
    h2::callCdecl<uint32_t>(0x005A1EF0, dest, begin, n);
    return n + dest;
}

} // namespace h2::impl
