// FUN_00425390 -- 0x00425390 -- vtable method (data ref 0x0063F588): tick counter; after 200 ticks (when the flag byte at +0x28 is clear) run the cleanup 0x00425850 and restart the count.
//
//   uint32_t __thiscall FUN_00425390(void* this, uint32_t unused);    // RET 4 (no direct caller); the stack argument is never read
//
//   n = ++this->0x18                                     // stored first
//   if (n <= 200) return n;                              // unsigned compare (`cmp eax,0xC8 ; jbe`); EAX = n
//   if (this->0x28 != 0) return (n & 0xFFFFFF00) | (byte)this->0x28;       // `mov al,[esi+0x28]` replaces only AL of EAX = n
//   r = 0x00425850(this);                                // __thiscall, no stack argument, plain RET; its EAX is fully written on every path (`mov eax,[ebx+0x10]` first) and is returned
//   this->0x18 = 0;
//   return r;
//
// Verified in the function lab (tests/lab/FUN_00425390.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00425390(void* self, void* /*edx*/, uint32_t /*unused*/) {
    const uint32_t n = h2::rd<uint32_t>(self, 0x18) + 1u;
    h2::wr<uint32_t>(self, 0x18, n);
    if (n <= 0xC8u) return n;
    const uint32_t flag = h2::rd<uint8_t>(self, 0x28);
    if (flag != 0u) return (n & 0xFFFFFF00u) | flag;
    const uint32_t r = h2::callThis<uint32_t>(0x00425850, self);
    h2::wr<uint32_t>(self, 0x18, 0u);
    return r;
}

} // namespace h2::impl
