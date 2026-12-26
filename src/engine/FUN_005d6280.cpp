// FUN_005d6280 -- 0x005D6280 -- scriptengine.cpp: string assign from a [begin, end) range into a growable string {begin +0, cursor +4, limit +8}: allocate len+1 bytes (unless the length
// wrapped to 0xFFFFFFFF), copy the range, NUL-terminate and return the cursor.
//
//   uint32_t __thiscall FUN_005d6280(void* this, const char* begin, const char* end);   // RET 8; EAX = the new cursor = end + ([this] - begin) = the address of the terminating NUL
//
//   len = end - begin ;  n = len + 1 ;
//   if (n <= 0xFFFFFFFE) {                                 // `cmp esi,-2 ; ja skip`
//       p = (n == 0) ? 0 : 0x005C9380(this, n) ;          // thiscall, one stack argument (RET 4): allocator
//       [this] = p ;  [this+4] = p ;  [this+8] = p + n ;
//   }
//   dst = [this] ;                                         // re-read
//   0x005A1EF0(dst, begin, len) ;                          // __cdecl copy (RET 0, `add esp,0xC`), result ignored
//   cur = end + (dst - begin) ;  [this+4] = cur ;  byte[cur] = 0 ;  return cur ;
//
// n == 0 happens only when len == 0xFFFFFFFF (n wraps to 0); `cmp esi,-2 ; ja` is then NOT taken (0 <= 0xFFFFFFFE), the `test esi,esi ; jnz` sends it to `xor eax,eax`. Both arguments are
// read through the pushed register frame (4 pushes), a1 at +0x14, a2 at +0x18 of the first frame. Verified in the function lab (tests/lab/FUN_005d6280.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall FUN_005d6280(void* self, void* /*edx*/, uint32_t begin, uint32_t end) {
    const uint32_t len = end - begin;
    const uint32_t n = len + 1u;
    if (n <= 0xFFFFFFFEu) {
        const uint32_t p = (n == 0u) ? 0u : h2::callThis<uint32_t>(0x005C9380, self, n);
        wr<uint32_t>(self, 0, p);
        wr<uint32_t>(self, 4, p);
        wr<uint32_t>(self, 8, p + n);
    }
    const uint32_t dst = rd<uint32_t>(self, 0);
    h2::callCdecl<uint32_t>(0x005A1EF0, dst, begin, len);
    const uint32_t cur = end + (dst - begin);
    wr<uint32_t>(self, 4, cur);
    wr<uint8_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(cur)), 0, 0);
    return cur;
}

} // namespace h2::impl
