// CPathRequestQueue_IterNext -- 0x00599750 -- fetch the next record of the iteration over the path-request ring buffer (zpathfinder3.cpp): returns a pointer to the record at the cursor and
// advances the cursor, or 0 when the cursor has reached the tail.
//
//   void* __thiscall CPathRequestQueue_IterNext(void* this);         // plain RET, no stack argument; EAX = record pointer, or 0
//
//   cur = [this+0x10] ;
//   if (cur == [this+0xC]) return 0 ;                                         // `xor eax,eax`
//   rec = [this+0] + cur * 0x2C ;                                             // 32-bit imul / add
//   [this+0x10] = (cur + 1) % [this+4] ;                                      // signed `idiv`, remainder; capacity 0 would fault in the original too
//   return rec ;
//
// EAX is written in full on both paths. Callers: RequestPath (0x0059AE0B, 0x0059AE44) and the tail jump of IterReset (0x00599746).
// Verified in the function lab (tests/lab/CPathRequestQueue_IterNext.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CPathRequestQueue_IterNext(void* self, void* /*edx*/) {
    const int32_t cur = h2::rd<int32_t>(self, 0x10);
    if (cur == h2::rd<int32_t>(self, 0xC)) return 0u;
    const uint32_t base = h2::rd<uint32_t>(self, 0x0);
    const uint32_t rec = static_cast<uint32_t>(cur) * 0x2Cu + base;
    const int32_t cap = h2::rd<int32_t>(self, 0x4);
    h2::wr<int32_t>(self, 0x10, static_cast<int32_t>(static_cast<uint32_t>(cur) + 1u) % cap);
    return rec;
}

} // namespace h2::impl
