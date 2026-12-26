// FUN_005e9210 -- 0x005E9210 -- vm_image_info.cpp: find the record of a 0x1C-byte-record table that covers index `key` in a CHAIN of table descriptors: each descriptor holds a first index
// at +0x104, a count at +0x108 and a record array pointer at +0x10C; the next descriptor is at +0x98 (0 ends the chain). Returns the address of the record `key - first` of the first
// descriptor with count != 0 and first <= key < first + count, or 0 when no descriptor covers it.
//
//   uint32_t __thiscall FUN_005e9210(void* this, uint32_t key);   // RET 4; EAX = the record address or 0 (full EAX on every path: `imul/add`, `xor eax,eax`)
//
//   for (d = this; ; d = [d+0x98]) {
//       n = [d+0x108];
//       if (n != 0) { first = [d+0x104]; if (key >= first && key < first + n) return ([d+0x10C] + (key - first) * 0x1C); }   // all unsigned (`jc`), first+n wraps like the original
//       if ([d+0x98] == 0) return 0;
//   }
// Convention from the asm: ECX read first (`[ecx+0x108]`), one stack argument, `ret 4`; no direct caller was inspected (the dump lists no caller).
// Verified in the function lab (tests/lab/FUN_005e9210.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e9210(void* self, void* /*edx*/, uint32_t key) {
    void* d = self;
    for (;;) {
        const uint32_t n = h2::rd<uint32_t>(d, 0x108);
        if (n != 0) {
            const uint32_t first = h2::rd<uint32_t>(d, 0x104);
            if (key >= first && key < first + n) {
                const uint32_t base = h2::rd<uint32_t>(d, 0x104);
                const uint32_t recs = h2::rd<uint32_t>(d, 0x10C);
                return (key - base) * 0x1Cu + recs;
            }
        }
        d = h2::rdp(d, 0x98);
        if (d == nullptr) return 0u;
    }
}

} // namespace h2::impl
