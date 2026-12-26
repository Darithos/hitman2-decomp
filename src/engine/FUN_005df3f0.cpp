// FUN_005df3f0 -- 0x005DF3F0 -- constructor of a byte buffer / vector with a reserved size (callers FUN_005e9640 x4, addMethod 0x005DF24A, setSignature x2, FUN_005e4de0, FUN_005e5080, FUN_005e5290):
// begin = end = allocate(n), capacity end = begin + n; nothing allocated for n == 0 or n == 0xFFFFFFFF.
//
//   void* __thiscall FUN_005df3f0(void* this, uint32_t unused, uint32_t n);   // RET 8 (two stack arguments, only the SECOND is read: `mov edi,[esp+0x10]` after two pushes); EAX = this
//
//   this->[0] = this->[4] = this->[8] = 0 ;
//   if (n > 0xFFFFFFFE) return this ;             // `cmp edi,-2 ; ja`: unsigned, only n == 0xFFFFFFFF
//   p = 0 ;  if (n != 0) p = 0x005C9380(n) ;      // __stdcall, RET 4, ECX not read (the script VM's allocator)
//   this->[0] = p ;  this->[4] = p ;  this->[8] = p + n ;
//   return this ;                                 // `mov eax,esi`: a full write
//
// Verified in the function lab (tests/lab/FUN_005df3f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005df3f0(void* self, void* /*edx*/, uint32_t /*unused*/, uint32_t n) {
    h2::wr<uint32_t>(self, 0, 0u);
    h2::wr<uint32_t>(self, 4, 0u);
    h2::wr<uint32_t>(self, 8, 0u);
    if (n <= 0xFFFFFFFEu) {
        uint32_t p = 0;
        if (n != 0) p = h2::callStd<uint32_t>(0x005C9380, n);
        h2::wr<uint32_t>(self, 0, p);
        h2::wr<uint32_t>(self, 4, p);
        h2::wr<uint32_t>(self, 8, p + n);
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
