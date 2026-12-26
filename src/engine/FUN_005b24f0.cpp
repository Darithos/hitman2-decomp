// FUN_005b24f0 -- 0x005B24F0 -- MYSTR::operator==(const MYSTR&) of zstring.cpp (PS2 twin 003B9DD0: `strcmp(this->String, Str->String) == 0`): compares the C strings pointed to by [this] and [other]
// byte by byte (the original unrolls the loop twice) until a byte differs or the terminating 0 matches.
//
//   uint32_t __thiscall FUN_005b24f0(const void* this, const void* other);       // RET 4; this = MYSTR (string pointer at +0), other = MYSTR*
//   EAX AT THE RET (the original builds a strcmp result and then tests it): equal: exactly 1 (the compare result 0, `setz cl`, `mov al,cl`). Different: the strcmp-like value (-1 when this's byte is
//   UNSIGNED-below the other's, else 1) with its LOW BYTE replaced by 0 (`mov al,cl` with cl = 0): 0xFFFFFF00 when below, 0 when above. Junk upper bits are therefore part of the contract: callers testing only
//   AL see 0/1, callers testing all of EAX see these values; reproduced exactly (do not turn it into a bool).
//
// pad 0x005B24FA (6 bytes: `lea ebx,[ebx]`, loop alignment filler, executed once on the way into the loop): not reproduced in the C++ (reported).
// Verified in the function lab (tests/lab/FUN_005b24f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b24f0(void* self, void* /*edx*/, const void* other) {
    using h2::rd;
    const uint8_t* b = static_cast<const uint8_t*>(h2::rdp(other, 0));    // esi = other->String
    const uint8_t* a = static_cast<const uint8_t*>(h2::rdp(self, 0));     // eax = this->String
    for (;;) {
        const uint8_t dl = *a;
        const uint8_t bl = *b;
        if (dl != bl) return dl < bl ? 0xFFFFFF00u : 0u;     // sbb eax,eax ; sbb eax,-1 -> -1 (borrow) / 1 ; setz cl -> 0 ; mov al,cl
        if (dl == 0) return 1u;                              // xor eax,eax ; setz cl -> 1 ; mov al,cl
        ++a;
        ++b;
    }
}

} // namespace h2::impl
