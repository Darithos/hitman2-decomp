// FUN_005997c0 -- 0x005997C0 -- pop the oldest request from the head of the path-request ring buffer (zpathfinder3.cpp): copy the 0x2C-byte record at the head to `out`, advance the head;
// returns 0 (in AL) when the ring is empty.
//
//   uint32_t __thiscall FUN_005997c0(void* this, void* out);         // RET 4; AL = 1 on success / 0 when empty; the upper 24 bits of EAX are explained below
//
// Layout: +0 record buffer (0x2C-byte records), +4 capacity, +8 head, +0xC tail.
//
//   head = [this+8] ;  tail = [this+0xC] ;
//   if (head == tail) return tail & 0xFFFFFF00 ;                    // empty: EAX was loaded with the TAIL (`mov eax,[ebx+0xC]`), `xor al,al` clears only AL
//   src = [this+0] + head * 0x2C ;                                  // 32-bit imul/add
//   copy 11 dwords src -> out ;                                     // `rep movsd`: ascending, dword by dword
//   q = ([this+8] + 1) / [this+4] ;  r = ... % ... ;                // the head and the capacity are RE-READ after the copy; ONE signed `idiv` (capacity 0 would fault in the original)
//   [this+8] = r ;
//   return (q & 0xFFFFFF00) | 1 ;                                   // `mov al,1`: EAX = the quotient with AL = 1
//
// EAX is never the caller's (it is loaded before the first branch), so no `entryEax`. Callers use only AL, but the upper bits are reproduced exactly.
// Verified in the function lab (tests/lab/FUN_005997c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005997c0(void* self, void* /*edx*/, void* out) {
    const uint32_t tail = h2::rd<uint32_t>(self, 0xC);
    const int32_t head = h2::rd<int32_t>(self, 0x8);
    if (static_cast<uint32_t>(head) == tail) return tail & 0xFFFFFF00u;
    const uint32_t base = h2::rd<uint32_t>(self, 0x0);
    const volatile uint32_t* src = reinterpret_cast<const volatile uint32_t*>(static_cast<uintptr_t>(static_cast<uint32_t>(head) * 0x2Cu + base));
    volatile uint32_t* dst = static_cast<volatile uint32_t*>(out);
    for (unsigned i = 0; i < 11u; ++i) dst[i] = src[i];
    const int32_t next = static_cast<int32_t>(static_cast<uint32_t>(h2::rd<int32_t>(self, 0x8)) + 1u);
    const int32_t cap = h2::rd<int32_t>(self, 0x4);
    const int32_t q = next / cap;
    const int32_t r = next % cap;
    h2::wr<int32_t>(self, 0x8, r);
    return (static_cast<uint32_t>(q) & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
