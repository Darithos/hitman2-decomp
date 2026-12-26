// FUN_005b2b60 -- 0x005B2B60 -- zstring.cpp: ZSTRING assignment from another ZSTRING (a small-string-optimised string: this[0] = pointer to the characters, this+4 = a 0x7C-byte inline buffer).
//
//   uint32_t __thiscall FUN_005b2b60(ZSTRING* this, ZSTRING* a1);   // RET 4; ECX = this (`mov ebx,ecx`); EAX = this on every path (`mov eax,ebx`)
//
//   if (a1 == this) return this ;
//   if (this[0] != this+4) release(this[0]) ;                              // allocator = *(*(0x006643CC)) (the .rdata constant holds the address 0x006A8C58 of the allocator-pointer global):
//                                                                          //   allocator != 0: allocator->vf3(p) (+0xC, one stack argument, callee pops); else CRT free 0x005A0D12(p) (__cdecl, `add esp,4`)
//   src = a1 ? a1[0] (its characters) : the default string at the .data address 0x006A537C ;
//   n = strlen(src) + 1 ;                                                  // `repne scasb`
//   this[0] = (n <= 0x7C) ? this+4 : alloc(n) ;                            // alloc: allocator != 0: allocator->vf1(n) (+4, one stack argument); else 0x005A0D7B(n & 0x1FFFFFFF) (__cdecl, `add esp,4`)
//   copy src (n bytes incl. the NUL, byte loop) to this[0] ;  return this ;
//
// The default string 0x006A537C is read through h2::g<uint8_t> (declared by the test as a global block). Slot 1 / slot 3 are read from the allocator object (receiver class not named: receiver unknown slot 1 / 3);
// the allocation result of slot 1 is stored to this[0], the original keeps it in EAX across the call (the allocator writes EAX, not driven otherwise).
// pad 0x005B2C4C (4 bytes `lea esp,[esp]`, loop head alignment of the default-string copy: executed in the original, skipped here).
// Verified in the function lab (tests/lab/FUN_005b2b60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
void* FUN_005b2b60_Allocator() {
    return reinterpret_cast<void*>(static_cast<uintptr_t>(h2::g<uint32_t>(h2::g<uint32_t>(0x006643CC))));
}
void FUN_005b2b60_Release(uint32_t p) {
    void* const alloc = FUN_005b2b60_Allocator();
    if (alloc != nullptr) h2::vcall<uint32_t>(alloc, 3, p);
    else h2::callCdecl<uint32_t>(0x005A0D12, p);
}
uint32_t FUN_005b2b60_Alloc(uint32_t n) {
    void* const alloc = FUN_005b2b60_Allocator();
    if (alloc != nullptr) return h2::vcall<uint32_t>(alloc, 1, n);
    return h2::callCdecl<uint32_t>(0x005A0D7B, n & 0x1FFFFFFFu);
}
} // namespace

uint32_t __fastcall FUN_005b2b60(void* self, void* /*edx*/, void* a1) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    if (self == a1) return me;
    const uint32_t cur = h2::rd<uint32_t>(self, 0);
    if (cur != me + 4) FUN_005b2b60_Release(cur);
    if (a1 != nullptr) {
        const uint8_t* const src = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(h2::rd<uint32_t>(a1, 0)));
        uint32_t n = 0;
        while (src[n] != 0) ++n;
        ++n;
        if (n <= 0x7C) h2::wr<uint32_t>(self, 0, me + 4);
        else h2::wr<uint32_t>(self, 0, FUN_005b2b60_Alloc(n));
        uint8_t* dst = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0)));
        const uint8_t* s = src;
        uint8_t ch;
        do { ch = *s++; *dst++ = ch; } while (ch != 0);
    } else {
        uint32_t n = 0;
        while (h2::g<uint8_t>(0x006A537C + n) != 0) ++n;
        ++n;
        if (n <= 0x7C) h2::wr<uint32_t>(self, 0, me + 4);
        else h2::wr<uint32_t>(self, 0, FUN_005b2b60_Alloc(n));
        uint8_t* dst = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0)));
        uint32_t k = 0;
        uint8_t ch;
        do { ch = h2::g<uint8_t>(0x006A537C + k); ++k; *dst++ = ch; } while (ch != 0);
    }
    return me;
}

} // namespace h2::impl
