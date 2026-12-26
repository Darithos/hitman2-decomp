// CPathRequestQueue_IterReset -- 0x00599730 -- start an iteration over the ring buffer of path requests (zpathfinder3.cpp): the cursor (+0x10) starts at the head (+8); when the queue is
// empty (head == tail) the result is 0, otherwise the cursor is moved to the slot after the head and the first record is fetched with IterNext.
//
//   void* __thiscall CPathRequestQueue_IterReset(void* this);        // plain RET, no stack argument; EAX = the record pointer of IterNext, or 0
//
//   head = [this+8] ;  cursor = head ;  [this+0x10] = head ;                 // `mov [ecx+0x10],eax` happens before the branch
//   if (head == [this+0xC]) return 0 ;                                        // empty: EAX = 0 (`xor eax,eax`)
//   [this+0x10] = (head + 1) % [this+4] ;                                     // signed `idiv`, the remainder (EDX); capacity 0 would fault in the original too
//   return IterNext(this) ;                                                   // `jmp 0x00599750` (tail jump, ECX = this, no stack arguments, plain RET)
//
// Layout (all offsets from the queue object): +0 record buffer (0x2C-byte records), +4 capacity, +8 head, +0xC tail, +0x10 iteration cursor.
// CALLEE-EAX: IterNext (0x00599750) writes EAX on both paths (`xor eax,eax` / `mov eax,esi`), so a plain call is exact. Caller: RequestPath (0x0059ADF0, 0x0059AE2F).
// Verified in the function lab (tests/lab/CPathRequestQueue_IterReset.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CPathRequestQueue_IterReset(void* self, void* /*edx*/) {
    const int32_t head = h2::rd<int32_t>(self, 0x8);
    const int32_t tail = h2::rd<int32_t>(self, 0xC);
    h2::wr<int32_t>(self, 0x10, head);
    if (head == tail) return 0u;
    const int32_t cap = h2::rd<int32_t>(self, 0x4);
    h2::wr<int32_t>(self, 0x10, static_cast<int32_t>(static_cast<uint32_t>(head) + 1u) % cap);
    return h2::callThis<uint32_t>(0x00599750, self);
}

} // namespace h2::impl
