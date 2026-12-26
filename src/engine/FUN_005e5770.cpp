// FUN_005e5770 -- 0x005E5770 -- SDL serialised size: (this->8 - this->4) + 0x15 + size1(this) + (this->0x24 ? size2(this->0x24) : 0).
//
//   uint32_t __thiscall FUN_005e5770(void* this);       // plain RET, no stack argument (one caller, 0x005E5727: `mov ecx,[esi+0x19] ; call`, EAX added to a running size)
//
//   n  = [this+8] - [this+4] + 0x15 ;
//   n += 0x005E5810(this) ;                       // __thiscall, no stack argument, plain RET (ECX read), EAX written in full on every path (`mov eax,4` / `add eax,4`)
//   p  = [this+0x24] ;                            // re-read after the first call
//   if (p) n += 0x005E5A80(p) ;                   // __thiscall, no stack argument, plain RET, EAX written in full (arithmetic ending in `add eax,4`)
//   return n ;                                    // EAX = ESI = the sum (full EAX)
//
// Both callees are also functions of this module (verified separately). Verified in the function lab (tests/lab/FUN_005e5770.cpp: both callees mocked). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e5770(void* self, void* /*edx*/) {
    uint32_t n = h2::rd<uint32_t>(self, 8);
    n -= h2::rd<uint32_t>(self, 4);
    n += 0x15u;
    n += h2::callThis<uint32_t>(0x005E5810, self);
    void* const p = h2::rdp(self, 0x24);
    if (p != nullptr) n += h2::callThis<uint32_t>(0x005E5A80, p);
    return n;
}

} // namespace h2::impl
