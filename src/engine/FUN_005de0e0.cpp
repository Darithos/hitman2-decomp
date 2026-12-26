// FUN_005de0e0 -- 0x005DE0E0 -- erase a range of a char vector/string: move the tail [src .. end] (+1 byte) down to dst and shorten the end pointer by (src - dst).
//
//   uint32_t __thiscall FUN_005de0e0(void* this, uint32_t dst, uint32_t src);        // RET 8; EAX = dst (`mov eax,esi`, all of EAX)
//
//   if (dst != src) {
//       0x005A1EF0(dst, src, [this+4] - src + 1);      // memmove: __cdecl (`add esp,0xC` by the caller), result dead; 258-byte routine, no ECX use
//       [this+4] = [this+4] + (dst - src);             // [this+4] is READ AGAIN after the call
//   }
//   return dst;
//
// Caller (direct): 0x005DF2DB in addMethod (`push [edx+4] ; push [edx]+eax ; mov ecx,edx ; call`).
// Verified in the function lab (tests/lab/FUN_005de0e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005de0e0(void* self, void* /*edx*/, uint32_t dst, uint32_t src) {
    if (dst != src) {
        const uint32_t n = h2::rd<uint32_t>(self, 4) - src + 1u;
        h2::callCdecl<uint32_t>(0x005A1EF0, dst, src, n);
        const uint32_t end = h2::rd<uint32_t>(self, 4);
        h2::wr<uint32_t>(self, 4, end + (dst - src));
    }
    return dst;
}

} // namespace h2::impl
