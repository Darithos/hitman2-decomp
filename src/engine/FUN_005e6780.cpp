// FUN_005e6780 -- 0x005E6780 -- scriptvm.cpp: "reset the string key" step of a script value: when the kind (low nibble of byte [this+0x9a]) is 4 or 5, compare the argument with the
// string at [this+0xe] and, when they are equal (or there is no string), set the kind to 1 and clear the string pointers.
//
//   uint32_t __thiscall FUN_005e6780(void* this, uint32_t str);      // RET 4; ECX = this
//
//   kind = byte[this+0x9a] & 0xF;                        // `mov al,[..]; and al,0xF` writes only AL
//   if (kind != 4 && kind != 5) return (entryEax & 0xFFFFFF00) | kind;       // entryEax = the CALLER's EAX
//   s = [this+0xe];
//   if (s != 0) {
//       r = 0x00619070(str, s);                          // __strcmpi, __cdecl (add esp,8), two arguments, EAX written in full
//       if (r != 0) return r;
//       word[this+0x9a] = (word[this+0x9a] & 0xFFF1) | 1;  [this+0xe] = 0;  [this+6] = 0;  return 0;
//   }
//   word[this+0x9a] = (word[this+0x9a] & 0xFFF1) | 1;  [this+6] = 0;  return 0;    // EAX = s = 0
//
// Verified in the function lab (tests/lab/FUN_005e6780.cpp, 0x00619070 mocked). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e6780(void* self, uint32_t entryEax, uint32_t str) {
    const uint32_t kind = h2::rd<uint8_t>(self, 0x9a) & 0xFu;
    if (kind != 4 && kind != 5) return (entryEax & 0xFFFFFF00u) | kind;
    const uint32_t s = h2::rd<uint32_t>(self, 0xe);
    if (s != 0) {
        const uint32_t r = h2::callCdecl<uint32_t>(0x00619070, str, s);
        if (r != 0) return r;
        const uint32_t w = h2::rd<uint16_t>(self, 0x9a);
        h2::wr<uint16_t>(self, 0x9a, static_cast<uint16_t>((w & 0xFFF1u) | 1u));
        h2::wr<uint32_t>(self, 0xe, 0);
        h2::wr<uint32_t>(self, 0x6, 0);
        return 0;
    }
    const uint32_t w = h2::rd<uint16_t>(self, 0x9a);
    h2::wr<uint16_t>(self, 0x9a, static_cast<uint16_t>((w & 0xFFF1u) | 1u));
    h2::wr<uint32_t>(self, 0x6, 0);
    return 0;
}

} // namespace h2::impl
