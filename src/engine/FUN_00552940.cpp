// FUN_00552940 -- 0x00552940 -- saveinv.cpp: append a block of bytes to a bounded byte buffer object (a write cursor + high-water mark + 0x4800 byte capacity).
//
//   uint32_t __thiscall FUN_00552940(void* this, const void* src, uint32_t n);   // RET 8; EAX = 0 (would not fit) or 1 (copied)
//
//   this+0 : write cursor (bytes used);  this+4 : high-water mark;  this+8 : the data area (0x4800 bytes)
//   if (this[0] + n > 0x4800) return 0;                       // unsigned 32-bit compare of cursor+n (wraps like the original), `jbe` = not above
//   copy n bytes src -> (char*)this + this[0] + 8              // `rep movsd` for n>>2 dwords, then `rep movsb` for n&3 bytes, both forward (direction flag clear)
//   cur = this[0] + n;  hw = this[4];                          // this[0] is RE-READ after the copy (a copy that overlaps the header would change it); this[4] read before the store
//   this[0] = cur;  if (cur > hw) this[4] = cur;               // unsigned
//   return 1;
//
// The copy is written as an explicit forward dword loop then a forward byte loop through volatile pointers (an overlapping copy behaves as the original's rep movs, and the compiler cannot turn
// it into memcpy/memmove). The original's `string_ops` are why this is not simply memcpy. Callee-saved registers ESI/EDI/EBX are saved and restored by the original and by the compiler alike.
// A cursor large enough to wrap cursor+n below 0x4800 would send the original to a wild address: not driven. Verified in tests/lab/FUN_00552940.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00552940(void* self, void* /*edx*/, const void* src, uint32_t n) {
    const uint32_t cur0 = h2::rd<uint32_t>(self, 0);
    if (cur0 + n > 0x4800u) return 0u;
    volatile const uint32_t* s4 = reinterpret_cast<volatile const uint32_t*>(src);
    volatile uint32_t* d4 = reinterpret_cast<volatile uint32_t*>(reinterpret_cast<uintptr_t>(self) + cur0 + 8u);
    for (uint32_t k = n >> 2; k != 0; --k) {
        const uint32_t t = *s4++;
        *d4++ = t;
    }
    volatile const uint8_t* s1 = reinterpret_cast<volatile const uint8_t*>(s4);
    volatile uint8_t* d1 = reinterpret_cast<volatile uint8_t*>(d4);
    for (uint32_t k = n & 3u; k != 0; --k) {
        const uint8_t t = *s1++;
        *d1++ = t;
    }
    const uint32_t cur = h2::rd<uint32_t>(self, 0) + n;
    const uint32_t hw = h2::rd<uint32_t>(self, 4);
    h2::wr<uint32_t>(self, 0, cur);
    if (cur > hw) h2::wr<uint32_t>(self, 4, cur);
    return 1u;
}

} // namespace h2::impl
