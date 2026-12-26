// FUN_005b24a0 -- 0x005B24A0 -- zstring.cpp: ZString "equals" (case-sensitive): compare the string at [this] with a C string, byte by byte (unsigned), return a bool.
//
//   uint32_t __thiscall FUN_005b24a0(void* this, const char* other);   // RET 4; EAX = 1 (equal), 0xFFFFFF00 (first differing byte of [this] < other's), 0 (greater)
//
//   a = [this] (char*), b = other;
//   loop: if (*a != *b) { diff }  else if (*a == 0) return equal;  a++, b++     // the original unrolls the loop by two, same semantics, never reads past a terminator
//
// EAX is exactly what the original builds (callers read AL as the bool): the equal path is `xor eax,eax ; xor ecx,ecx ; test eax,eax ; setz cl ; mov al,cl` = 1; the mismatch path is
// `sbb eax,eax ; sbb eax,-1` (= -1 when the first byte is below, +1 when above: unsigned byte compare) then the same `setz cl ; mov al,cl` with a non-zero EAX: AL = 0, so EAX = 0xFFFFFF00
// resp. 0x00000000. Bits 8..31 are NOT zero in the "below" case: return the full value.
// Convention from the asm: ECX = this (`mov eax,[ecx]`), one stack argument, `ret 4`.
// Verified in the function lab (tests/lab/FUN_005b24a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b24a0(void* self, void* /*edx*/, const char* other) {
    const uint8_t* a = static_cast<const uint8_t*>(h2::rdp(self, 0));
    const uint8_t* b = reinterpret_cast<const uint8_t*>(other);
    for (;;) {
        const uint8_t x = *a;
        const uint8_t y = *b;
        if (x != y) return (x < y) ? 0xFFFFFF00u : 0u;
        if (x == 0) return 1u;
        ++a;
        ++b;
    }
}

} // namespace h2::impl
