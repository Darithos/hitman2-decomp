// FUN_004155e0 -- 0x004155E0 -- sysinterface.cpp: copy the first whitespace-delimited word of `src` to `dst` (skip leading whitespace, copy up to the next whitespace or NUL, terminate), return src advanced past the word.
//
//   char* __fastcall FUN_004155e0(char* dst /*ECX*/, const char* src /*EDX*/);   // TRUE REGISTER CONVENTION: ECX and EDX are inputs (`mov esi,edx ; mov edi,ecx`), no stack arg, plain RET
//                                                                              // (no direct caller found, convention read from the asm); EAX = src after the word (ESI)
//
//   ch = *src;  while (ws(ch)) { ch = *++src; }      // ws = 0x00415630: argument in CL ONLY (cmp cl,0x20 / 9 / 0xD / 0xA), returns AL (only AL is tested here)
//   ch = *src;  while (ch != 0 && !ws(ch)) { *dst++ = *src++; ch = *src; }
//   *dst = 0;  return src;
//
// The helper is a pure CL predicate; it is called with ECX = the zero-extended character (the original leaves the upper 24 bits of ECX as garbage, which the callee never reads).
// Verified in the function lab (tests/lab/FUN_004155e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline bool F55e0_ws(uint8_t ch) { return (h2::callThis<uint32_t>(0x00415630, reinterpret_cast<void*>(static_cast<uintptr_t>(ch))) & 0xFFu) != 0u; }
}

uint32_t __fastcall FUN_004155e0(char* dst, const char* src) {
    uint8_t ch = static_cast<uint8_t>(*src);
    if (F55e0_ws(ch)) {
        do {
            ch = static_cast<uint8_t>(src[1]);
            ++src;
        } while (F55e0_ws(ch));
    }
    ch = static_cast<uint8_t>(*src);
    if (ch != 0) {
        while (!F55e0_ws(ch)) {
            *dst = *src;
            ch = static_cast<uint8_t>(src[1]);
            ++dst;
            ++src;
            if (ch == 0) break;
        }
    }
    *dst = 0;
    return reinterpret_cast<uint32_t>(src);
}

} // namespace h2::impl
