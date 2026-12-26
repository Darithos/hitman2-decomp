// FUN_0040a970 -- 0x0040A970 -- actions.cpp: constructor of an action-group-like node: sets the header fields, hands (a1 ? a1+4 : 0) to 0x0040AAB0, duplicates the name string a2[0] on the heap and
// hands a2[+0x10] to 0x0040AAE0.
//
//   void* __thiscall FUN_0040a970(void* this, void* a1, const void** a2);   // RET 8 (two stack arguments); EAX = this
//
//   [this+0] = 2;  [this+8] = 0;  [this+0xC] = 0;  [this+4] = this;  [this+0x1A] = 0;
//   0x0040AAB0(this /*ECX*/, a1 != 0 ? a1 + 4 : 0);           // __thiscall, one stack argument, RET 4
//   s = a2[0];  if (s != 0) {
//       n = strlen(s) + 1;                                      // `or ecx,-1 ; xor eax,eax ; repne scasb ; not ecx` = strlen + 1
//       d = 0x004DFA10(n);  [this+8] = d;                       // 0x004DFA10: __cdecl, one argument (RET, caller add esp,4)
//       copy a2[0] (re-read from memory after the call) byte by byte to d, including the terminating NUL
//   }
//   0x0040AAE0(this /*ECX*/, a2[+0x10]);                      // __thiscall, one stack argument, RET 4
//   return this;                                               // mov eax,esi
//
// Writes the fields in the original's order; `repne scasb` is a plain strlen over the string read at the entry of the sequence (the pointer is read once into EDI; the copy re-reads [a2] after the allocation call).
// pad 0x0040A9CF (1 byte, `nop`, loop alignment): skipped. The queue's blocker=string_ops is only this strlen.
// Verified in the function lab (tests/lab/FUN_0040a970.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040a970(void* self, void* /*edx*/, void* a1, void* a2) {
    h2::wr<uint32_t>(self, 0x0, 2u);
    h2::wr<uint32_t>(self, 0x8, 0u);
    h2::wr<uint32_t>(self, 0xC, 0u);
    h2::wr<uint32_t>(self, 0x4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    h2::wr<uint32_t>(self, 0x1A, 0u);
    const uint32_t arg = (a1 != nullptr) ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)) + 4u : 0u;
    h2::callThis<uint32_t>(0x0040AAB0, self, arg);
    const char* const s = reinterpret_cast<const char*>(h2::rd<uint32_t>(a2, 0));
    if (s != nullptr) {
        uint32_t n = 0u;
        while (s[n] != 0) ++n;
        ++n;
        const uint32_t d = h2::callCdecl<uint32_t>(0x004DFA10, n);
        h2::wr<uint32_t>(self, 0x8, d);
        const uint8_t* src = reinterpret_cast<const uint8_t*>(h2::rd<uint32_t>(a2, 0));
        uint8_t* dst = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(d));
        uint8_t ch;
        do {
            ch = *src++;
            *dst++ = ch;
        } while (ch != 0);
    }
    h2::callThis<uint32_t>(0x0040AAE0, self, h2::rd<uint32_t>(a2, 0x10));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
