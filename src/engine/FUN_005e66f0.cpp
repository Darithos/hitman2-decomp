// FUN_005e66f0 -- 0x005E66F0 -- push one dword onto a growable dword array (scriptvm.cpp): doubles the capacity when full, then appends.
//
//   uint32_t __thiscall FUN_005e66f0(void* this, uint32_t value);     // RET 4; EAX = the count BEFORE the increment (the last `mov eax,[esi+0x4a]`)
//
//   fields (packed): [this+0x42] data pointer, [this+0x46] capacity, [this+0x4a] count.
//   if (count >= capacity) {                    // `cmp [esi+4a],eax ; jc skip` (unsigned)
//       old = data; data = 0x005D4FD0(capacity * 8);          // allocator: __cdecl, one argument
//       for (i = 0; i < [this+0x46]; ++i) data[i] = old[i];   // [this+0x46] and [this+0x42] re-read each pass, as the original does
//       0x005F4400(old);                                       // free: __cdecl, one argument
//       [this+0x46] = capacity * 2;
//   }
//   data[count] = value; count++; return count_before;
//
// Verified in the function lab (tests/lab/FUN_005e66f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e66f0(void* self, void* /*edx*/, uint32_t value) {
    const uint32_t cap = h2::rd<uint32_t>(self, 0x46);
    if (h2::rd<uint32_t>(self, 0x4a) >= cap) {
        void* const old = h2::rdp(self, 0x42);
        const uint32_t nd = h2::callCdecl<uint32_t>(0x005D4FD0, cap * 8u);
        h2::wr<uint32_t>(self, 0x42, nd);
        if (h2::rd<uint32_t>(self, 0x46) != 0) {
            uint32_t i = 0;
            do {
                void* const dst = h2::rdp(self, 0x42);
                h2::wr<uint32_t>(dst, i * 4u, h2::rd<uint32_t>(old, i * 4u));
                ++i;
            } while (i < h2::rd<uint32_t>(self, 0x46));
        }
        h2::callCdecl<uint32_t>(0x005F4400, reinterpret_cast<uint32_t>(old));
        h2::wr<uint32_t>(self, 0x46, cap * 2u);
    }
    const uint32_t n = h2::rd<uint32_t>(self, 0x4a);
    void* const data = h2::rdp(self, 0x42);
    h2::wr<uint32_t>(data, n * 4u, value);
    h2::wr<uint32_t>(self, 0x4a, h2::rd<uint32_t>(self, 0x4a) + 1u);
    return n;
}

} // namespace h2::impl
