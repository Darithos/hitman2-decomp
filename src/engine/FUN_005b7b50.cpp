// FUN_005b7b50 -- 0x005B7B50 -- iozip.cpp: step through the ring of 20 string pointers (history list of the same class as FUN_005b7aa0 / FUN_005b7d10: pointers at this+0xFB7, current
// index at this+0x10D7) to the next (flag != 0) or previous (flag == 0) NON-NULL entry and copy that string into the line buffer this+0x1008; store its length at this+0x10CF.
//
//   uint32_t __thiscall FUN_005b7b50(void* this, uint32_t forward);       // RET 4; EAX = 0 on every reachable path (see below)
//
//   if (this[0xFB7] == 0) return 0;                                       // no history at all (EAX = that 0)
//   if (low byte of `forward`) do { i = ++this[0x10D7]; if (i == 20) this[0x10D7] = 0; } while (this[0xFB7 + this[0x10D7] * 4] == 0);
//   else                       do { i = --this[0x10D7]; if (i == -1) this[0x10D7] = 19; } while (this[0xFB7 + this[0x10D7] * 4] == 0);
//   src = this[0xFB7 + this[0x10D7] * 4]; if (src == 0) return index;     // dead: the loop above only exits on a non-null entry
//   copy the NUL-terminated string src to this+0x1008 (including the NUL);
//   this[0x10CF] = strlen(this + 0x1007);                                 // `repne scasb` from one byte BEFORE the copy (a leading NUL byte at +0x1007 would count 0)
//   return 0;                                                             // `xor eax,eax` before the scan
//
// Convention from the asm: ECX read first (`mov edx,ecx`), one stack argument (only its low byte is tested: `mov al,[esp+8]`), `ret 4`. The original pads with `lea esp,[esp]` at 0x005B7B69
// (7 bytes of alignment filler inside the size, executed on the forward path; not reproduced). Verified in the function lab (tests/lab/FUN_005b7b50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b7b50(void* self, void* /*edx*/, uint32_t forward) {
    if (h2::rd<uint32_t>(self, 0xFB7) == 0u) return 0u;
    if ((forward & 0xFFu) != 0u) {
        for (;;) {
            const uint32_t i = h2::rd<uint32_t>(self, 0x10D7) + 1u;
            h2::wr<uint32_t>(self, 0x10D7, i);
            if (i == 0x14u) h2::wr<uint32_t>(self, 0x10D7, 0u);
            const uint32_t j = h2::rd<uint32_t>(self, 0x10D7);
            if (h2::rd<uint32_t>(self, 0xFB7u + j * 4u) != 0u) break;
        }
    } else {
        for (;;) {
            const uint32_t i = h2::rd<uint32_t>(self, 0x10D7) - 1u;
            h2::wr<uint32_t>(self, 0x10D7, i);
            if (i == 0xFFFFFFFFu) h2::wr<uint32_t>(self, 0x10D7, 0x13u);
            const uint32_t j = h2::rd<uint32_t>(self, 0x10D7);
            if (h2::rd<uint32_t>(self, 0xFB7u + j * 4u) != 0u) break;
        }
    }
    const uint32_t idx = h2::rd<uint32_t>(self, 0x10D7);
    uint32_t src = h2::rd<uint32_t>(self, 0xFB7u + idx * 4u);
    if (src == 0u) return idx;
    uint32_t dst = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x1008u;
    uint8_t ch;
    do {
        ch = h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(src)), 0);
        ++src;
        h2::wr<uint8_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(dst)), 0, ch);
        ++dst;
    } while (ch != 0);
    uint32_t len = 0;
    while (h2::rd<uint8_t>(self, 0x1007u + len) != 0) ++len;
    h2::wr<uint32_t>(self, 0x10CF, len);
    return 0u;
}

} // namespace h2::impl
