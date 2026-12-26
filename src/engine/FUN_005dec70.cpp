// FUN_005dec70 -- 0x005DEC70 -- opaquetype.cpp: find-or-append in a growable array of dwords. [this+4] = the array object A (data pointer A+0, capacity A+4, count A+8).
//
//   uint32_t __thiscall FUN_005dec70(void* this, uint32_t a1);   // ECX = this (read first: `mov esi,[ecx+4]`), one stack argument, RET 4
//
//   for (i = 0; i < count; ++i) if (data[i] == a1) return i;                         // unsigned `jc` loop, EAX = i
//   if (count >= capacity) {                                                         // `cmp ecx,eax ; jc skip`: grow
//       old = data; newCap = capacity * 2;
//       data = operator_new(newCap * 4);                                             // 0x005D4FD0, cdecl, one argument (size in bytes = capacity * 8)
//       for (i = 0; i < capacity; ++i) data[i] = old[i];                             // capacity and data are RE-READ from A on every pass (mocks / callees may not change them)
//       operator_delete(old);                                                        // 0x005F4400, cdecl, one argument
//       capacity = newCap;
//   }
//   data[count] = a1;  count = count + 1;  return count - 1;                         // count re-read after the growth
//
// EAX at the RET: the found index, or the old count (`lea eax,[esi-1]`); every path writes the full EAX. The original's alignment filler `lea esp,[esp]` (7 bytes at 0x005DECB9) sits before the
// copy loop: pad 0x005DECB9(7 bytes, skipped here; it is a no-op on the stack pointer).
// Calls: 0x005D4FD0 (cdecl, plain RET, `add esp,4` after the call) and 0x005F4400 (cdecl, plain RET, `add esp,4`): both h2::callCdecl.
// Verified in the function lab (tests/lab/FUN_005dec70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dec70(void* self, void* /*edx*/, uint32_t a1) {
    void* const A = h2::rdp(self, 4);
    const uint32_t count = h2::rd<uint32_t>(A, 8);
    if (count > 0) {
        const uint8_t* p = static_cast<const uint8_t*>(h2::rdp(A, 0));
        for (uint32_t i = 0; i < count; ++i, p += 4) {
            if (h2::rd<uint32_t>(p, 0) == a1) return i;
        }
    }
    const uint32_t cap = h2::rd<uint32_t>(A, 4);
    if (count >= cap) {
        void* const old = h2::rdp(A, 0);
        const uint32_t newCap = cap * 2;
        const uint32_t fresh = h2::callCdecl<uint32_t>(0x005D4FD0, newCap * 4);
        h2::wr<uint32_t>(A, 0, fresh);
        for (uint32_t i = 0; i < h2::rd<uint32_t>(A, 4); ++i) {
            h2::wr<uint32_t>(h2::rdp(A, 0), 4 * i, h2::rd<uint32_t>(old, 4 * i));
        }
        h2::callCdecl<uint32_t>(0x005F4400, (uint32_t)(uintptr_t)old);
        h2::wr<uint32_t>(A, 4, newCap);
    }
    const uint32_t n = h2::rd<uint32_t>(A, 8);
    h2::wr<uint32_t>(h2::rdp(A, 0), 4 * n, a1);
    h2::wr<uint32_t>(A, 8, n + 1);
    return n;
}

} // namespace h2::impl
