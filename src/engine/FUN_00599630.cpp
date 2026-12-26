// FUN_00599630 -- 0x00599630 -- constructor of a CPathRequestQueue (zpathfinder3.cpp): remember the capacity, allocate capacity*0x2C bytes, reset head and tail.
//
//   void* __thiscall FUN_00599630(void* this, int32_t capacity);     // RET 4; EAX = this (ESI)
//
//   [this+4]   = capacity ;
//   [this+0]   = 0x004DFA10(capacity * 0x2C) ;      // the game's operator-new style allocator, __cdecl, one stack argument (`add esp,4` in the caller); result stored as is
//   [this+8]   = 0 ; [this+0xC] = 0 ;               // head, tail (EAX = 0 from `xor eax,eax`)
//   return this ;
//
// The allocator result is only STORED (EAX is overwritten afterwards by `mov eax,esi`), so its EAX behaviour does not reach the caller. The size multiplication is a 32-bit `imul`.
// Verified in the function lab (tests/lab/FUN_00599630.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00599630(void* self, void* /*edx*/, uint32_t capacity) {
    h2::wr<uint32_t>(self, 0x4, capacity);
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, capacity * 0x2Cu);
    h2::wr<uint32_t>(self, 0x0, p);
    h2::wr<uint32_t>(self, 0x8, 0u);
    h2::wr<uint32_t>(self, 0xC, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
