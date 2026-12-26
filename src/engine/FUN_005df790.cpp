// FUN_005df790 -- 0x005DF790 -- hostinterface.cpp: assign a C string to a string holder with a 16-bit capacity at [this+0x10] and a heap buffer at [this+0xC]; reallocates when the
// string (with its NUL) does not fit.
//
//   uint32_t __thiscall FUN_005df790(void* this, const char* str);      // RET 4; ECX = this; EAX = (X & 0xFFFFFF00) | 1  (the last write is `mov al,1`)
//
//   len = strlen(str);  cap = (uint32_t)word[this+0x10] - 1;                       // `movzx eax,word ; dec eax`: 0 gives 0xFFFFFFFF (never smaller than len)
//   X = cap;
//   if (len > cap) {                                                               // `cmp ecx,eax ; jbe skip` (unsigned)
//       0x005F4400([this+0xC]);                                                    // free: __cdecl, one argument
//       n = strlen(str) + 1;  word[this+0x10] = (uint16)n;
//       X = 0x005D4FD0((uint32)(uint16)n);  [this+0xC] = X;                        // allocator: __cdecl, one argument, EAX = the pointer
//   }
//   copy str including the NUL to [this+0xC] (re-read);  return (X & 0xFFFFFF00) | 1;
//   (the `repne scasb` length loops are written as C++ loops; `rep` string ops here only read the argument string)
//
// pad 0x005DF7DE(2 bytes `mov edi,edi`, skipped in this version). Verified in the function lab (tests/lab/FUN_005df790.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

static uint32_t strlen_005df790(const uint8_t* s) {
    uint32_t n = 0;
    while (s[n] != 0) ++n;
    return n;
}

uint32_t __fastcall FUN_005df790(void* self, void* /*edx*/, const char* str) {
    const uint8_t* const s = reinterpret_cast<const uint8_t*>(str);
    const uint32_t len = strlen_005df790(s);
    const uint32_t cap = static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x10)) - 1u;
    uint32_t x = cap;
    if (len > cap) {
        h2::callCdecl<uint32_t>(0x005F4400, h2::rd<uint32_t>(self, 0xc));
        const uint32_t n = strlen_005df790(s) + 1u;
        h2::wr<uint16_t>(self, 0x10, static_cast<uint16_t>(n));
        x = h2::callCdecl<uint32_t>(0x005D4FD0, static_cast<uint32_t>(static_cast<uint16_t>(n)));
        h2::wr<uint32_t>(self, 0xc, x);
    }
    uint8_t* d = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0xc)));
    const uint8_t* p = s;
    uint8_t ch;
    do {
        ch = *p++;
        *d++ = ch;
    } while (ch != 0);
    return (x & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
