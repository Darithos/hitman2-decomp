// FUN_00409150 -- 0x00409150 -- find the entry whose key (+8 of each 16-byte entry from 0x006820C0) equals `key`: return &entry (0x006820C0 + 16*i), or 0 when not found.
//
//   uint32_t __stdcall FUN_00409150(uint32_t key);                  // RET 4, ECX not read (callers: `push key ; mov ecx,x ; call`: the receiver is ignored)
//
//   k = [0x006820C8]; if (k == 0) return 0;
//   for (i = 0, p = 0x006820C8; ; ) { if (key == k) return (i << 4) + 0x006820C0; k = [p + 0x10]; p += 0x10; ++i; if (k == 0) return 0; }
// EAX is written in full on every path (xor eax,eax / shl+add). The table ends at the first entry whose key is 0.
// Globals read: the keys 0x006820C8 + 16*i.
// Verified in the function lab (tests/lab/FUN_00409150.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00409150(void* /*ecx*/, void* /*edx*/, uint32_t key) {
    uint32_t cur = h2::g<uint32_t>(0x006820C8);
    if (cur == 0u) return 0u;
    uint32_t i = 0;
    uint32_t p = 0x006820C8;
    for (;;) {
        if (key == cur) return (i << 4) + 0x006820C0u;
        cur = h2::g<uint32_t>(p + 0x10);
        p += 0x10;
        ++i;
        if (cur == 0u) return 0u;
    }
}

} // namespace h2::impl
