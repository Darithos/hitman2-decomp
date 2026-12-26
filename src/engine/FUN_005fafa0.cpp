// FUN_005fafa0 -- 0x005FAFA0 -- advance a ring of N records (stride 0x5B, current index at this+8, count at this+0x17D) to the next record that the check 0x005FAD50 accepts.
//
//   uint32_t __thiscall FUN_005fafa0(void* this);     // plain RET, no stack argument (convention from the asm: `mov esi,ecx`, no stack read)
//
//   rec(i) = this + i * 0x5B ;  [this+0x181] = 0 ;
//   r = rec([this+8]) ; if (r[0x58] && r[0x20]) r[0x59] = 1 ;                 // flag the current record
//   n = [this+0x17D] ; if (n <= 0) return n ;                                  // signed `jle`
//   for (k = 0; k < n; ++k) {                                                  // n re-read from [this+0x17D] after every record
//       i = [this+8] + 1 ; [this+8] = i ; if (i == n) [this+8] = 0 ;
//       r = rec([this+8]) ;
//       if (r[0x58]) {
//           ret = 0x005FAD50(this = r + 0x10) ;                                // thiscall, RET 0, returns a bool in AL
//           if (AL(ret) != 0) return ret ;
//           al = rec([this+8])[0x5A] ; [this+0x181] = al ;
//           if (al != 0) { --[this+8] ; if ([this+8] >= 0) return (ret & 0xFFFFFF00) | al ; n = [this+0x17D] ; [this+8] = n ; return n ; }
//       }
//       n = [this+0x17D] ;
//   }
//   return n ;
//
// EAX: at the exits it is n (the last [this+0x17D] read), the full result of 0x005FAD50 (AL != 0), or that result with AL replaced by r[0x5A] (the dec / jns exit). Callee-EAX rule: the
// call at 005FAFF8 enters with EAX = the record base (`lea eax,[ecx+esi]`, it survives `lea ecx,[eax+0x10]`) and goes through a naked preload thunk (CallThisEax0).
// The ring arithmetic uses 32-bit wrap-around like the original's imul.
// Verified in the function lab (tests/lab/FUN_005fafa0.cpp; the callee mocked, pass-through for the entry EAX). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- original __thiscall callee without stack arguments.
__declspec(naked) uint32_t __stdcall FAFA0_CallThisEax0(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
inline uint32_t FAFA0_Rec(void* self, uint32_t idx) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + idx * 0x5Bu; }
inline void* FAFA0_P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall FUN_005fafa0(void* self, void* /*edx*/) {
    uint32_t rec = FAFA0_Rec(self, h2::rd<uint32_t>(self, 8));
    h2::wr<uint8_t>(self, 0x181, 0u);
    if (h2::rd<uint8_t>(FAFA0_P(rec), 0x58) != 0u) {
        if (h2::rd<uint8_t>(FAFA0_P(rec), 0x20) != 0u) h2::wr<uint8_t>(FAFA0_P(rec), 0x59, 1u);
    }
    uint32_t n = h2::rd<uint32_t>(self, 0x17D);
    int32_t k = 0;
    if (static_cast<int32_t>(n) <= 0) return n;
    do {
        const uint32_t i = h2::rd<uint32_t>(self, 8) + 1u;
        h2::wr<uint32_t>(self, 8, i);
        if (i == n) h2::wr<uint32_t>(self, 8, 0u);
        rec = FAFA0_Rec(self, h2::rd<uint32_t>(self, 8));
        if (h2::rd<uint8_t>(FAFA0_P(rec), 0x58) != 0u) {
            const uint32_t r = FAFA0_CallThisEax0(h2::resolveCall(0x005FAD50), rec + 0x10u, rec);
            if ((r & 0xFFu) != 0u) return r;
            const uint8_t al = h2::rd<uint8_t>(FAFA0_P(FAFA0_Rec(self, h2::rd<uint32_t>(self, 8))), 0x5A);
            h2::wr<uint8_t>(self, 0x181, al);
            if (al != 0u) {
                const uint32_t d = h2::rd<uint32_t>(self, 8) - 1u;
                h2::wr<uint32_t>(self, 8, d);
                if (static_cast<int32_t>(d) >= 0) return (r & 0xFFFFFF00u) | al;
                n = h2::rd<uint32_t>(self, 0x17D);
                h2::wr<uint32_t>(self, 8, n);
                return n;
            }
        }
        n = h2::rd<uint32_t>(self, 0x17D);
        ++k;
    } while (k < static_cast<int32_t>(n));
    return n;
}

} // namespace h2::impl
