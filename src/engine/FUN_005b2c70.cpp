// FUN_005b2c70 -- 0x005B2C70 -- zstring.cpp: ZSTRING append of another ZSTRING (operator+=; sibling of FUN_005b2b60: this[0] = pointer to the characters, this+4 = a 0x7C-byte inline buffer).
//
//   uint32_t __thiscall FUN_005b2c70(ZSTRING* this, ZSTRING* a1);   // RET 4; ECX = this (`mov ebx,ecx`); EAX = this on every path (`mov eax,ebx`)
//
//   if (a1 == this || a1 == 0) return this ;
//   cur = this[0] ;  lenB = strlen(cur) ;  lenA = strlen(a1[0]) ;
//   if (cur == this+4 && lenB + lenA + 1 < 0x7C) { append a1[0] (lenA + 1 bytes, NUL included) at cur + lenB ; return this ; }      // `rep movsd` + `rep movsb`, in place
//   buf = alloc(lenB + lenA + 1) ;                                         // allocator = *(*(0x006643CC)) (the .rdata constant holds the address 0x006A8C58 of the allocator-pointer global):
//                                                                          //   allocator != 0: allocator->vf1(n) (+4, one stack argument, callee pops); else 0x005A0D7B(n & 0x1FFFFFFF) (__cdecl, `add esp,4`)
//   copy cur to buf (byte loop incl. the NUL) ;  copy a1[0] (re-read; lenA + 1 bytes) to buf + lenB ;
//   if (this[0] != this+4) release(this[0]) ;                              // allocator->vf3(p) (+0xC, one stack argument) or CRT free 0x005A0D12(p) (__cdecl, `add esp,4`)
//   this[0] = buf ;  return this ;
//
// Receiver class of slot 1 / 3 (the allocator object) not named: receiver unknown slot 1 / 3; the slot results are only stored (this[0]) / ignored.
// pad 0x005B2D2E (2 bytes `mov edi,edi`, loop head alignment of the byte copy: executed in the original, skipped here).
// Verified in the function lab (tests/lab/FUN_005b2c70.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
void* FUN_005b2c70_Allocator() {
    return reinterpret_cast<void*>(static_cast<uintptr_t>(h2::g<uint32_t>(h2::g<uint32_t>(0x006643CC))));
}
uint32_t Len(const uint8_t* s) {
    uint32_t n = 0;
    while (s[n] != 0) ++n;
    return n;
}
inline uint8_t* P8(uint32_t p) { return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_005b2c70(void* self, void* /*edx*/, void* a1) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    if (self == a1 || a1 == nullptr) return me;
    const uint32_t cur = h2::rd<uint32_t>(self, 0);
    if (cur == me + 4) {
        const uint8_t* const src = P8(h2::rd<uint32_t>(a1, 0));
        const uint32_t lenA = Len(src);
        const uint32_t lenB = Len(P8(cur));
        if (lenB + lenA + 1 < 0x7C) {
            std::memcpy(P8(cur) + lenB, src, lenA + 1);
            return me;
        }
    }
    const uint32_t lenA = Len(P8(h2::rd<uint32_t>(a1, 0)));
    const uint32_t lenB = Len(P8(cur));
    const uint32_t n = lenB + lenA + 1;
    uint32_t buf;
    void* const alloc = FUN_005b2c70_Allocator();
    if (alloc != nullptr) buf = h2::vcall<uint32_t>(alloc, 1, n);
    else buf = h2::callCdecl<uint32_t>(0x005A0D7B, n & 0x1FFFFFFFu);
    {
        const uint8_t* s = P8(h2::rd<uint32_t>(self, 0));
        uint8_t* d = P8(buf);
        uint8_t ch;
        do { ch = *s++; *d++ = ch; } while (ch != 0);
    }
    const uint8_t* const src = P8(h2::rd<uint32_t>(a1, 0));
    const uint32_t n2 = Len(src) + 1;
    std::memcpy(P8(buf) + Len(P8(buf)), src, n2);
    const uint32_t old = h2::rd<uint32_t>(self, 0);
    if (old != me + 4) {
        void* const alloc2 = FUN_005b2c70_Allocator();
        if (alloc2 != nullptr) h2::vcall<uint32_t>(alloc2, 3, old);
        else h2::callCdecl<uint32_t>(0x005A0D12, old);
    }
    h2::wr<uint32_t>(self, 0, buf);
    return me;
}

} // namespace h2::impl
