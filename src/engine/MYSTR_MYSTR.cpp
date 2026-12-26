// MYSTR::MYSTR -- 0x005B2A60 -- zstring.cpp: copy-style constructor of the small-buffer string object from the string pointer stored in another object (a1 -> [a1] = C string; null -> the default string at the .data address 0x006A537C).
//   s = [a1] ? [a1] : (const char*)0x006A537C;   n = strlen(s) + 1;
//   p = (n <= 0x7C) ? this + 4 (the inline buffer) : (A ? A->vf1(n) (+4, 1 arg) : 0x005A0D7B(n & 0x1FFFFFFF) (cdecl, 1 arg))   with A = *[0x006643CC] (= [0x006A8C58], the allocator object);
//   [this] = p;   copy s (with its NUL) to p;   return this
//
//   uint32_t __thiscall MYSTR_MYSTR(void* this, const char* const* a1);   // RET 4;  EAX = this (full: `mov eax,ebx`)
//   Globals: 0x006A8C58 via the .rdata dword 0x006643CC (read once per allocation); the default string at 0x006A537C is read through its address (an address-of immediate in the original, not a gated global: the test declares it as a
//   fixture so the lab can set its length). receiver unknown slot 1 (the allocator class is not identified). C++; the strlen / copy are byte loops. pad 0x005B2AB9 (7 bytes `lea esp,[esp]`) skipped in C++.
// Verified in the function lab (tests/lab/MYSTR_MYSTR.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall MYSTR_MYSTR(void* self, void* /*edx*/, const char* const* a1) {
    const char* const sp = *a1;
    const char* const s = sp ? sp : reinterpret_cast<const char*>(static_cast<uintptr_t>(0x006A537C));
    uint32_t n = 0;
    while (s[n] != 0) ++n;
    ++n;
    uint32_t p;
    if (n <= 0x7Cu) {
        p = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 4u;
    } else {
        void* const a = h2::rdp(h2::gp(0x006643CC), 0);
        if (a != nullptr) p = h2::vcall<uint32_t>(a, 1, n);
        else p = h2::callCdecl<uint32_t>(0x005A0D7B, n & 0x1FFFFFFFu);
    }
    h2::wr<uint32_t>(self, 0, p);
    char* const dst = reinterpret_cast<char*>(static_cast<uintptr_t>(p));
    uint32_t i = 0;
    char ch;
    do { ch = s[i]; dst[i] = ch; ++i; } while (ch != 0);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
