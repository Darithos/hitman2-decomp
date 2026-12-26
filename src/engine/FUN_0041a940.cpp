// FUN_0041a940 -- 0x0041A940 -- vtable slot 1 of the heap-wrapper class (vtable 0x0063C078): allocate `size` bytes, first from the first sub-heap in the
// array [this+0x31 + n*4] (n = [this+0x45]) when there is no overflow and n != 0, else with the main allocator 0x0041A980.
//
//   uint32_t __thiscall FUN_0041a940(void* this, uint32_t size);       // RET 4; EAX = the result of 0x005B9470 when it is non-zero, else the result of 0x0041A980
//
//   if ([this+0x49] == 0 && (n = [this+0x45]) != 0) { r = 0x005B9470(tbl[n] = [this+0x31+n*4], size);  if (r != 0) return r; }   // __thiscall(ecx = that heap), RET 4
//   return 0x0041A980(this, size);                                                                                                   // __thiscall, RET 4
// The fields at +0x45 / +0x49 / +0x31 are unaligned dwords of a packed object (read through memcpy).
// EAX: both callees write ALL of EAX on every path (0x005B9470: `lea eax,[edx+4]` / `xor eax,eax`; 0x0041A980: `add eax,0x10` after a store; read in the asm), so no entryEax
// handling. Convention: vtable-only (ECX = this), both callees confirmed by their ecx reads and RET 4.
// Verified in the function lab (tests/lab/FUN_0041a940.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall FUN_0041a940(void* self, void* /*edx*/, uint32_t size) {
    if (rd<uint32_t>(self, 0x49) == 0) {
        const uint32_t n = rd<uint32_t>(self, 0x45);
        if (n != 0) {
            void* const heap = rdp(self, 0x31 + n * 4);
            const uint32_t r = h2::callThis<uint32_t>(0x005B9470, heap, size);
            if (r != 0) return r;
        }
    }
    return h2::callThis<uint32_t>(0x0041A980, self, size);
}

} // namespace h2::impl
