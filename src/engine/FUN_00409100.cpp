// FUN_00409100 -- 0x00409100 -- walk the 16-byte-stride action table at 0x006820C0 (key at +8, count at +0xC) and store each entry's running prefix sum of the counts in its dword +0.
//
//   uint32_t __thiscall FUN_00409100(void);                         // plain RET, no stack argument and ECX is not read (caller: `call 0x00409100` right after `mov [esi],vtable`)
//
//   if ([0x006820C8] == 0) return 0;                                // EAX = the key just loaded (0)
//   sum = 0; p = 0x006820CC;                                        // p = &entry[i].count
//   do { cnt = [p]; [p - 0xC] = sum; p += 0x10; sum += cnt; } while ([p - 4] != 0);        // [p-4] = the next entry's key
//   return p;                                                       // EAX = the ADDRESS 0x006820CC + 16*n (n = number of entries): the loop's pointer register
// Globals: reads keys 0x006820C8 + 16*i and counts 0x006820CC + 16*i, writes the sums at 0x006820C0 + 16*i (the lab declares the whole table region).
// Verified in the function lab (tests/lab/FUN_00409100.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00409100(void* /*ecx*/, void* /*edx*/) {
    const uint32_t key0 = h2::g<uint32_t>(0x006820C8);
    if (key0 == 0u) return key0;
    uint32_t sum = 0;
    uint32_t p = 0x006820CC;
    uint32_t next;
    do {
        const uint32_t cnt = h2::g<uint32_t>(p);
        h2::gset<uint32_t>(p - 0xC, sum);
        p += 0x10;
        sum += cnt;
        next = h2::g<uint32_t>(p - 4);
    } while (next != 0u);
    return p;
}

} // namespace h2::impl
