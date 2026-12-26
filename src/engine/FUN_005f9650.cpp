// FUN_005f9650 -- 0x005F9650 -- free a whole chain of the handle pool: give every entry from `first` to the end of the chain back to the free list.
//
//   uint32_t __thiscall FUN_005f9650(void* this, uint32_t first);   // RET 4 (caller: the thunk 0x005EF4A0 `add ecx,0x852 ; jmp`; no direct call of its own seen)
//
//   idx = first;
//   if (idx == 0x80000000) return <caller's EAX>;                   // nothing ran: EAX untouched -> `entryEax` (the hook stub passes the caller's EAX in EDX)
//   do { cur = idx; idx = entry(cur).next;                          // [this + cur*8 + 0xC] is read BEFORE the release call rewrites it
//        r = 0x005F95F0(this, cur);                                 // __thiscall, RET 4; ECX = this survives the call; EAX = its argument
//   } while (idx != 0x80000000);
//   return r;                                                       // the result of the last 0x005F95F0 call (it writes all of EAX)
//
// Verified in the function lab (tests/lab/FUN_005f9650.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f9650(void* self, uint32_t entryEax, uint32_t first) {
    if (first == 0x80000000u) return entryEax;
    uint32_t idx = first;
    uint32_t r = entryEax;
    do {
        const uint32_t cur = idx;
        idx = h2::rd<uint32_t>(self, static_cast<uintptr_t>(cur) * 8 + 0xC);
        r = h2::callThis<uint32_t>(0x005F95F0, self, cur);
    } while (idx != 0x80000000u);
    return r;
}

} // namespace h2::impl
