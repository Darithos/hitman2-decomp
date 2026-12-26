// FUN_00552900 -- 0x00552900 -- read `count` bytes from a saveinv.cpp stream object into a buffer: copy them from the object's data area and advance its position. Called ten times by
// FUN_00555300 (0x00555329 ...), always `push count ; lea eax,[buf] ; push eax ; mov ecx,stream ; call` and then `cmp eax,count`.
//
//   uint32_t __thiscall FUN_00552900(void* this, void* dst, uint32_t count);    // RET 8; EAX = 0 (not enough data) or count (all of EAX on both paths)
//
//   this layout: [+0] = read position (bytes), [+4] = size, data at +8.
//   if (pos + count > size) return 0;                 // 32-bit unsigned: `lea ecx,[esi+eax] ; cmp ecx,edi ; jbe`; a wrapping sum is NOT detected (the original copies on)
//   rep movsd (count >> 2 dwords) ; rep movsb (count & 3 bytes)   // from this + 8 + pos to dst, forward, DF clear, in this order
//   [this] = [this] + count;                          // `mov ecx,[edx]` RE-READS the position after the copy (dst may overlap the header); stores the sum
//   return count;                                     // `mov eax,[esp+8]` at the start, never overwritten
//
// Verified in the function lab (tests/lab/FUN_00552900.cpp). Not hooked into the game. The `string_ops` flag was no obstacle: the copies are driven (including dst overlapping the
// object) with counts up to 0x40.
#include <cstdint>
#include <intrin.h>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00552900(void* self, void* /*edx*/, void* dst, uint32_t count) {
    const uint32_t pos = h2::rd<uint32_t>(self, 0);
    const uint32_t size = h2::rd<uint32_t>(self, 4);
    if (pos + count > size) return 0u;
    const uint8_t* src = static_cast<const uint8_t*>(self) + pos + 8u;
    uint8_t* d = static_cast<uint8_t*>(dst);
    const uint32_t n4 = count >> 2;
    __movsd(reinterpret_cast<unsigned long*>(d), reinterpret_cast<const unsigned long*>(src), n4);
    __movsb(d + n4 * 4u, src + n4 * 4u, count & 3u);
    const uint32_t cur = *static_cast<volatile const uint32_t*>(self);      // re-read after the copy, like the original
    *static_cast<volatile uint32_t*>(self) = cur + count;
    return count;
}

} // namespace h2::impl
