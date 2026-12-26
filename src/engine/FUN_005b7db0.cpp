// FUN_005b7db0 -- 0x005B7DB0 -- iozip.cpp: append a character `count` times to the text buffer embedded in the object (buffer at this+0x1007, length at this+0x10CF), each time only when the
// character-class helper 0x005AADC8 accepts it; the buffer is kept NUL-terminated.
//
//   uint32_t __thiscall FUN_005b7db0(void* this, uint32_t ch, uint32_t count);       // RET 8; EAX = see below
//
//   n = count & 0xFFFF ; if (n == 0) n = 1 ;                                  // `and eax,0xffff ; jnz ; mov eax,1`
//   c = (uint8_t)ch ;                                                         // `mov bl,[esp+0x14]`; the helper gets the SIGN-EXTENDED byte (`movsx ebp,bl`)
//   do {
//       if (0x005AADC8((int8)c) != 0) {                                       // __cdecl, ONE argument (`push ebp ; call ; add esp,4`), RET 0, does not read ECX
//           i = [this+0x10CF] ;  this[0x1007 + i] = c ;                       // `mov byte [eax+esi+0x1007],bl`
//           i = [this+0x10CF] + 1 ;  [this+0x10CF] = i ;  this[0x1007 + i] = 0 ;   // the length is RE-READ, then stored incremented; EAX = i
//       }
//   } while (--n != 0) ;
//   return EAX of the LAST pass: i (the new length) when the helper accepted, else 0 (EAX = the helper's result which `test eax,eax ; jz` found zero) ;
// The helper writes the full EAX on every path (`and eax,0x157` / the result of 0x005A518B), so the result is the helper's own value or 0.
// ALIGNMENT FILLER: pad 005B7DCF(1 byte nop, executed once before the loop) is not reproduced.
// Verified in the function lab (tests/lab/FUN_005b7db0.cpp; 0x005AADC8 is mocked). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b7db0(void* self, void* /*edx*/, uint32_t ch, uint32_t count) {
    uint32_t n = count & 0xFFFFu;
    if (n == 0) n = 1;
    const uint8_t c = static_cast<uint8_t>(ch);
    const uint32_t arg = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(c)));
    uint32_t eax = 0;
    do {
        eax = h2::callCdecl<uint32_t>(0x005AADC8, arg);
        if (eax != 0) {
            const uint32_t i0 = h2::rd<uint32_t>(self, 0x10CF);
            h2::wr<uint8_t>(self, i0 + 0x1007u, c);
            const uint32_t i1 = h2::rd<uint32_t>(self, 0x10CF) + 1u;
            h2::wr<uint32_t>(self, 0x10CF, i1);
            h2::wr<uint8_t>(self, i1 + 0x1007u, 0);
            eax = i1;
        }
    } while (--n != 0);
    return eax;
}

} // namespace h2::impl
