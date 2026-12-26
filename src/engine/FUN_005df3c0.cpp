// FUN_005df3c0 -- 0x005DF3C0 -- constructor of a pointer vector (caller 0x005DF265 in addMethod): capacity = n, size = 0, buffer = allocate(n * 4).
//
//   void* __thiscall FUN_005df3c0(void* this, uint32_t n);        // RET 4; EAX = this
//
//   this->[4] = n ;  this->[8] = 0 ;
//   this->[0] = 0x005D4FD0(n << 2) ;             // __cdecl (`add esp,4` after it), ECX not read: the script VM's allocator; the multiplication wraps at 32 bits (`shl eax,2`)
//   return this ;                                // `mov eax,esi`: a full write
//
// Store order: [4], [8], the allocator call, then [0]. Verified in the function lab (tests/lab/FUN_005df3c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005df3c0(void* self, void* /*edx*/, uint32_t n) {
    h2::wr<uint32_t>(self, 4, n);
    h2::wr<uint32_t>(self, 8, 0u);
    const uint32_t p = h2::callCdecl<uint32_t>(0x005D4FD0, n << 2);
    h2::wr<uint32_t>(self, 0, p);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
