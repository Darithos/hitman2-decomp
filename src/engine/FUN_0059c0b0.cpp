// FUN_0059c0b0 -- 0x0059C0B0 -- number of significant bits of a value (floor(log2(v)) + 1; 0 for 0), time-slicing helper (timeslicing.h).
//
//   uint32_t __fastcall FUN_0059c0b0(uint32_t v /*ECX*/);      // true register convention: the VALUE is in ECX (caller 0x0059F9F5: `movzx ecx,byte [..] ; call`), plain RET, no stack argument
//
//   eax = 0 ; while (v != 0) { v >>= 1 (arithmetic, SAR) ; ++eax ; } ; return eax ;
// EAX is written in full (`xor eax,eax` then INC). A negative value would never reach 0 under SAR (the original hangs); the callers pass a byte.
// Verified in the function lab (tests/lab/FUN_0059c0b0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_0059c0b0(uint32_t v, void* /*edx*/) {
    uint32_t n = 0;
    int32_t x = static_cast<int32_t>(v);
    if (x != 0) {
        do {
            x >>= 1;
            ++n;
        } while (x != 0);
    }
    return n;
}

} // namespace h2::impl
