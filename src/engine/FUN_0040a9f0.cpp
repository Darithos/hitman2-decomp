// FUN_0040a9f0 -- 0x0040A9F0 -- actions.cpp: construct an action-map list node (kind 2) from a reference `a1` and a descriptor `a2`: initialise the header, duplicate the name string of a2, copy a2's flag dword.
//
//   void* __thiscall FUN_0040a9f0(void* this, void* a1, void* a2);   // RET 8; EAX = this (`mov eax,esi`)
//
//   [this] = 2; [this+8] = 0; [this+0xC] = 0; [this+4] = this; [this+0x1A] = 0;
//   0x0040AAB0(this /*ECX*/, a1 ? a1 + 4 : 0);                     // __thiscall, RET 4
//   if (0x005B3060(a2)) {                                          // __thiscall, plain RET: `mov eax,[ecx] ; ret` (a2's name pointer), called three times with ECX = a2
//       s = 0x005B3060(a2);  p = 0x004DFA10(strlen(s) + 1);        // `repne scasb` ; operator new, __cdecl, one argument
//       [this+8] = p;  s = 0x005B3060(a2);  strcpy(p, s);          // byte copy loop up to and including the NUL
//   }
//   0x0040AAE0(this /*ECX*/, [a2 + 0xA7]);                         // __thiscall, RET 4
//   return this;
//
// EAX is ESI = this on every path; no callee result reaches it. The three 0x005B3060 calls are made exactly as in the original (the mock may return different pointers).
// Convention: __thiscall, two stack arguments, RET 8; ECX is the first thing read (`mov esi,ecx`). Slots: none.
// Verified in the function lab (tests/lab/FUN_0040a9f0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040a9f0(void* self, void* /*edx*/, void* a1, void* a2) {
    h2::wr<uint32_t>(self, 0, 2u);
    h2::wr<uint32_t>(self, 8, 0u);
    h2::wr<uint32_t>(self, 0xC, 0u);
    h2::wr<uint32_t>(self, 4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    h2::wr<uint32_t>(self, 0x1A, 0u);
    h2::callThis<uint32_t>(0x0040AAB0, self, a1 != nullptr ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)) + 4u : 0u);
    if (h2::callThis<uint32_t>(0x005B3060, a2) != 0u) {
        const uint8_t* s = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x005B3060, a2)));
        uint32_t n = 0;
        while (s[n] != 0) ++n;
        ++n;                                                         // `repne scasb ; not ecx` = strlen + 1
        const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, n);
        h2::wr<uint32_t>(self, 8, p);
        const uint8_t* src = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x005B3060, a2)));
        uint8_t* dst = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 8)));   // `mov edx,[esi+8]` after the call
        uint8_t ch;
        do { ch = *src++; *dst++ = ch; } while (ch != 0);
    }
    h2::callThis<uint32_t>(0x0040AAE0, self, h2::rd<uint32_t>(a2, 0xA7));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
