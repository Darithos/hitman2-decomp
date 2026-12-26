// FUN_005e7aa0 -- 0x005E7AA0 -- SDL engine: allocate n+1 bytes for a (begin, end) pair: [this+4] = p ; [this+8] = p + n + 1 ; returns p + n + 1.
//
//   uint32_t __thiscall FUN_005e7aa0(void* this, uint32_t n);      // RET 4; caller 0x005E8565 (FUN_005E8550: `push eax ; lea ecx,[edi+0x88] ; call`)
//
//   len = n + 1 ;  p = 0x005D4FD0(len) ;      // __cdecl (plain RET; `add esp,4` after the call), allocator: its first instruction writes EAX, so the entry EAX plays no role
//   [this+4] = p ;  e = p + len ;  [this+8] = e ;  return e ;
// EAX at the RET = p + len (`add eax,edi`, all of EAX). Verified in the function lab (tests/lab/FUN_005e7aa0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e7aa0(void* self, void* /*edx*/, uint32_t n) {
    const uint32_t len = n + 1u;
    const uint32_t p = h2::callCdecl<uint32_t>(0x005D4FD0, len);
    h2::wr<uint32_t>(self, 4, p);
    const uint32_t e = p + len;
    h2::wr<uint32_t>(self, 8, e);
    return e;
}

} // namespace h2::impl
