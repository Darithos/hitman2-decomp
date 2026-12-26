// CPathRequestQueue_AddRequest -- 0x00599780 -- push one 0x2C-byte request record onto the tail of the path-request ring buffer (zpathfinder3.cpp); returns 0 (in AL) when the ring is full.
//
//   uint32_t __thiscall CPathRequestQueue_AddRequest(void* this, const void* record);     // RET 4; AL = 1 on success / 0 when full; the upper 24 bits of EAX are the signed QUOTIENT, see below
//
// Layout: +0 record buffer (0x2C-byte records), +4 capacity, +8 head, +0xC tail, +0x10 iteration cursor.
//
//   tail = [this+0xC] ;  q1 = (tail + 1) / [this+4] ;  r1 = (tail + 1) % [this+4] ;     // ONE signed `idiv` (capacity 0 would fault in the original too)
//   if (r1 == [this+8]) return q1 & 0xFFFFFF00 ;                    // full: `xor al,al` clears only AL, so EAX = the idiv quotient with the low byte cleared
//   dst = [this+0] + tail * 0x2C ;                                  // 32-bit imul/add; dst and `record` may be anywhere
//   copy 11 dwords record -> dst ;                                  // `rep movsd`: ascending, dword by dword (an overlapping source behaves like the original's)
//   q2 = ([this+0xC] + 1) / [this+4] ;  r2 = ... % ... ;            // the tail and the capacity are RE-READ after the copy (a second `idiv`)
//   [this+0xC] = r2 ;
//   return (q2 & 0xFFFFFF00) | 1 ;                                  // `mov al,1`: EAX = the second quotient with AL = 1
//
// EAX is NOT the caller's: both paths leave the idiv quotient in EAX (`cdq ; idiv` writes EAX), so no `entryEax`. Callers use only AL (a bool result), but the upper bits are reproduced exactly.
// Verified in the function lab (tests/lab/CPathRequestQueue_AddRequest.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CPathRequestQueue_AddRequest(void* self, void* /*edx*/, const void* record) {
    const int32_t tail = h2::rd<int32_t>(self, 0xC);
    const int32_t next1 = static_cast<int32_t>(static_cast<uint32_t>(tail) + 1u);
    const int32_t cap1 = h2::rd<int32_t>(self, 0x4);
    const int32_t q1 = next1 / cap1;
    const int32_t r1 = next1 % cap1;
    if (r1 == h2::rd<int32_t>(self, 0x8)) return static_cast<uint32_t>(q1) & 0xFFFFFF00u;
    const uint32_t base = h2::rd<uint32_t>(self, 0x0);
    const volatile uint32_t* src = static_cast<const volatile uint32_t*>(record);
    volatile uint32_t* dst = reinterpret_cast<volatile uint32_t*>(static_cast<uintptr_t>(static_cast<uint32_t>(tail) * 0x2Cu + base));
    for (unsigned i = 0; i < 11u; ++i) dst[i] = src[i];
    const int32_t next2 = static_cast<int32_t>(static_cast<uint32_t>(h2::rd<int32_t>(self, 0xC)) + 1u);
    const int32_t cap2 = h2::rd<int32_t>(self, 0x4);
    const int32_t q2 = next2 / cap2;
    const int32_t r2 = next2 % cap2;
    h2::wr<int32_t>(self, 0xC, r2);
    return (static_cast<uint32_t>(q2) & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
