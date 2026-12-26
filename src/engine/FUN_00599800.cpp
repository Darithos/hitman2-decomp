// FUN_00599800 -- 0x00599800 -- peek at the oldest request of the path-request ring buffer (zpathfinder3.cpp): copy the 0x2C-byte record at the head to `out` WITHOUT advancing the head;
// returns 0 (in AL) when the ring is empty.
//
//   uint32_t __thiscall FUN_00599800(void* this, void* out);         // RET 4; AL = 1 on success / 0 when empty; the upper 24 bits of EAX are explained below
//
// Layout: +0 record buffer (0x2C-byte records), +4 capacity, +8 head, +0xC tail.
//
//   head = [this+8] ;  tail = [this+0xC] ;
//   if (head == tail) return tail & 0xFFFFFF00 ;                    // empty: EAX was loaded with the TAIL (`mov eax,[ecx+0xC]`), `xor al,al` clears only AL
//   base = [this+0] ;                                               // `mov eax,[ecx]`
//   copy 11 dwords (base + head * 0x2C) -> out ;                    // `rep movsd`: ascending, dword by dword; 32-bit imul/add
//   return (base & 0xFFFFFF00) | 1 ;                                // `mov al,1`: EAX is the BUFFER POINTER with AL = 1 (the copy does not touch EAX)
//
// EAX is never the caller's (it is loaded before the first branch), so no `entryEax`. Callers use only AL, but the upper bits are reproduced exactly.
// Verified in the function lab (tests/lab/FUN_00599800.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00599800(void* self, void* /*edx*/, void* out) {
    const uint32_t tail = h2::rd<uint32_t>(self, 0xC);
    const int32_t head = h2::rd<int32_t>(self, 0x8);
    if (static_cast<uint32_t>(head) == tail) return tail & 0xFFFFFF00u;
    const uint32_t base = h2::rd<uint32_t>(self, 0x0);
    const volatile uint32_t* src = reinterpret_cast<const volatile uint32_t*>(static_cast<uintptr_t>(static_cast<uint32_t>(head) * 0x2Cu + base));
    volatile uint32_t* dst = static_cast<volatile uint32_t*>(out);
    for (unsigned i = 0; i < 11u; ++i) dst[i] = src[i];
    return (base & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
