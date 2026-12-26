// FUN_005a0460 -- 0x005A0460 -- timeslicing.h: load a packed record (a pathfinder time-slicing / navigation block) from a byte stream into `this`.
// The stream holds counts (u16) each followed by that many fixed-size elements; when `alloc` == 1 every array is first allocated with 0x004DFA10
// (the engine's allocator, __cdecl(size), plain RET) and the pointer stored in its field; then the elements are copied in (rep movsd + rep movsb in the
// original: a forward copy of n bytes). Fields (all unaligned; counts u16, array pointers u32):
//   +0x47 = u32;  +0x29 = u16 w (the width of the +0x71 table);
//   +0x51 n  -> +0x53 [n * 0x16]     +0x57 n -> +0x59 [n * 12]     +0x6F n -> +0x71 [n * w * 4]     +0x5D n -> +0x5F [n * 4]
//   +0x63 n  -> +0x65 [n * 10]       +0x85 n -> +0x87 [n * 12]     and, only when byte [this+4] != 0, +0x8B [n(+0x85) * 4] (no count of its own)
//   +0x69 n  -> +0x6B [n * 4]        +0x75 n -> +0x77 [n * 10] and +0x7B [n bytes] (two allocations)        +0x7F n -> +0x81 [n bytes]
//   then five 12-byte vectors to +0x2B, +0x3B, +0x05, +0x11, +0x1D, and two dwords to +0x37 and +0x4B.
// Every count is re-read from `this` where the original re-reads it (`movzx reg, word ptr [ebx+..]` after the allocation and after the copy); an
// allocation size uses the value the original holds in a register (the count just read from the stream, or the re-read one where the original re-reads).
//
//   uint32_t __thiscall FUN_005a0460(void* this, const uint8_t* src, uint32_t alloc);   // RET 8; ECX read first (`mov ebx,ecx`)
//   EAX = the number of bytes consumed: (end - src) + 4 (the last dword read sits at end - 4 .. end).
//
// 0x004DFA10 reads only [esp+4] (its size argument; checked in its listing: it writes that slot and tail-jumps to the CRT allocator) and ignores ECX,
// so it is called as callCdecl. The original pushes both sizes of the +0x77 / +0x7B pair and pops them with ONE `add esp,8` at 0x005A0739 (deferred
// cdecl cleanup, the first size still on the stack during the second call): not a consuming leftover, the callee never reads past [esp+4].
// Verified in the function lab (tests/lab/FUN_005a0460.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// rep movsd (n >> 2 dwords) then rep movsb (n & 3 bytes), forward, as the original copies
void FUN_005a0460_Copy(void* dst, const uint8_t* src, uint32_t n) {
    uint8_t* d = static_cast<uint8_t*>(dst);
    const uint32_t dw = n >> 2;
    for (uint32_t i = 0; i < dw; ++i) h2::wr<uint32_t>(d, 4 * i, h2::rd<uint32_t>(src, 4 * i));
    for (uint32_t i = 0; i < (n & 3u); ++i) d[4 * dw + i] = src[4 * dw + i];
}
uint32_t FUN_005a0460_Alloc(uint32_t size) { return h2::callCdecl<uint32_t>(0x004DFA10, size); }
} // namespace

uint32_t __fastcall FUN_005a0460(void* self, void* /*edx*/, const uint8_t* src, uint32_t alloc) {
    uint8_t* t = static_cast<uint8_t*>(self);
    const uint8_t* p = src;

    h2::wr<uint32_t>(t, 0x47, h2::rd<uint32_t>(p, 0));
    p += 4;
    h2::wr<uint16_t>(t, 0x29, h2::rd<uint16_t>(p, 0));
    p += 2;
    uint16_t n = h2::rd<uint16_t>(p, 0);
    p += 2;
    h2::wr<uint16_t>(t, 0x51, n);

    // +0x51 x 0x16 bytes -> +0x53
    if (alloc == 1) h2::wr<uint32_t>(t, 0x53, FUN_005a0460_Alloc((uint32_t)n * 0x16));
    {
        const uint32_t sz = (uint32_t)h2::rd<uint16_t>(t, 0x51) * 0x16;
        FUN_005a0460_Copy(h2::rdp(t, 0x53), p, sz);
        const uint32_t adv = (uint32_t)h2::rd<uint16_t>(t, 0x51) * 0x16;
        n = h2::rd<uint16_t>(p, adv);
        p += adv + 2;
        h2::wr<uint16_t>(t, 0x57, n);
    }
    // +0x57 x 12 -> +0x59
    if (alloc == 1) h2::wr<uint32_t>(t, 0x59, FUN_005a0460_Alloc((uint32_t)n * 12));
    {
        const uint32_t sz = (uint32_t)h2::rd<uint16_t>(t, 0x57) * 12;
        FUN_005a0460_Copy(h2::rdp(t, 0x59), p, sz);
        const uint32_t adv = (uint32_t)h2::rd<uint16_t>(t, 0x57) * 12;
        n = h2::rd<uint16_t>(p, adv);
        p += adv + 2;
        h2::wr<uint16_t>(t, 0x6F, n);
    }
    // +0x6F x (+0x29) x 4 -> +0x71
    if (alloc == 1) {
        const uint32_t w = h2::rd<uint16_t>(t, 0x29);
        h2::wr<uint32_t>(t, 0x71, FUN_005a0460_Alloc((uint32_t)n * w * 4));
    }
    {
        const uint32_t w = h2::rd<uint16_t>(t, 0x29);
        const uint32_t m = h2::rd<uint16_t>(t, 0x6F);
        FUN_005a0460_Copy(h2::rdp(t, 0x71), p, m * w * 4);
        const uint32_t m2 = h2::rd<uint16_t>(t, 0x6F);
        const uint32_t cnt = m2 * h2::rd<uint16_t>(t, 0x29);
        n = h2::rd<uint16_t>(p, cnt * 4);
        p += cnt * 4;
        h2::wr<uint16_t>(t, 0x5D, n);
        p += 2;
    }
    // +0x5D x 4 -> +0x5F
    if (alloc == 1) h2::wr<uint32_t>(t, 0x5F, FUN_005a0460_Alloc((uint32_t)h2::rd<uint16_t>(t, 0x5D) * 4));
    {
        const uint32_t sz = (uint32_t)h2::rd<uint16_t>(t, 0x5D) * 4;
        FUN_005a0460_Copy(h2::rdp(t, 0x5F), p, sz);
        const uint32_t adv = (uint32_t)h2::rd<uint16_t>(t, 0x5D) * 4;
        n = h2::rd<uint16_t>(p, adv);
        p += adv + 2;
        h2::wr<uint16_t>(t, 0x63, n);
    }
    // +0x63 x 10 -> +0x65
    if (alloc == 1) h2::wr<uint32_t>(t, 0x65, FUN_005a0460_Alloc((uint32_t)n * 10));
    {
        const uint32_t sz = (uint32_t)h2::rd<uint16_t>(t, 0x63) * 10;
        FUN_005a0460_Copy(h2::rdp(t, 0x65), p, sz);
        const uint32_t adv = (uint32_t)h2::rd<uint16_t>(t, 0x63) * 10;
        n = h2::rd<uint16_t>(p, adv);
        p += adv + 2;
        h2::wr<uint16_t>(t, 0x85, n);
    }
    // +0x85 x 12 -> +0x87, and (byte +4) +0x85 x 4 -> +0x8B
    if (alloc == 1) h2::wr<uint32_t>(t, 0x87, FUN_005a0460_Alloc((uint32_t)n * 12));
    {
        const uint32_t sz = (uint32_t)h2::rd<uint16_t>(t, 0x85) * 12;
        FUN_005a0460_Copy(h2::rdp(t, 0x87), p, sz);
        const uint32_t m = h2::rd<uint16_t>(t, 0x85);
        p += m * 12;
        if (t[4] != 0) {
            if (alloc == 1) h2::wr<uint32_t>(t, 0x8B, FUN_005a0460_Alloc(m * 4));
            const uint32_t sz2 = (uint32_t)h2::rd<uint16_t>(t, 0x85) * 4;
            FUN_005a0460_Copy(h2::rdp(t, 0x8B), p, sz2);
            p += (uint32_t)h2::rd<uint16_t>(t, 0x85) * 4;
        }
    }
    // +0x69 x 4 -> +0x6B
    n = h2::rd<uint16_t>(p, 0);
    p += 2;
    h2::wr<uint16_t>(t, 0x69, n);
    if (alloc == 1) h2::wr<uint32_t>(t, 0x6B, FUN_005a0460_Alloc((uint32_t)n * 4));
    {
        const uint32_t sz = (uint32_t)h2::rd<uint16_t>(t, 0x69) * 4;
        FUN_005a0460_Copy(h2::rdp(t, 0x6B), p, sz);
        const uint32_t adv = (uint32_t)h2::rd<uint16_t>(t, 0x69) * 4;
        n = h2::rd<uint16_t>(p, adv);
        p += adv + 2;
        h2::wr<uint16_t>(t, 0x75, n);
    }
    // +0x75 x 10 -> +0x77 and +0x75 bytes -> +0x7B
    if (alloc == 1) {
        h2::wr<uint32_t>(t, 0x77, FUN_005a0460_Alloc((uint32_t)n * 10));
        h2::wr<uint32_t>(t, 0x7B, FUN_005a0460_Alloc(h2::rd<uint16_t>(t, 0x75)));
    }
    {
        const uint32_t sz = (uint32_t)h2::rd<uint16_t>(t, 0x75) * 10;
        FUN_005a0460_Copy(h2::rdp(t, 0x77), p, sz);
        const uint32_t m = h2::rd<uint16_t>(t, 0x75);
        void* d = h2::rdp(t, 0x7B);
        p += m * 10;
        FUN_005a0460_Copy(d, p, m);
        const uint32_t adv = h2::rd<uint16_t>(t, 0x75);
        n = h2::rd<uint16_t>(p, adv);
        p += adv + 2;
        h2::wr<uint16_t>(t, 0x7F, n);
    }
    // +0x7F bytes -> +0x81
    if (alloc == 1) h2::wr<uint32_t>(t, 0x81, FUN_005a0460_Alloc(n));
    {
        const uint32_t sz = h2::rd<uint16_t>(t, 0x7F);
        FUN_005a0460_Copy(h2::rdp(t, 0x81), p, sz);
        p += h2::rd<uint16_t>(t, 0x7F);
    }
    // five 12-byte vectors, then two dwords
    static const uint32_t kVec[5] = {0x2B, 0x3B, 0x05, 0x11, 0x1D};
    for (uint32_t k = 0; k < 5; ++k) {
        h2::wr<uint32_t>(t, kVec[k], h2::rd<uint32_t>(p, 0));
        h2::wr<uint32_t>(t, kVec[k] + 4, h2::rd<uint32_t>(p, 4));
        h2::wr<uint32_t>(t, kVec[k] + 8, h2::rd<uint32_t>(p, 8));
        p += 12;
    }
    h2::wr<uint32_t>(t, 0x37, h2::rd<uint32_t>(p, 0));
    const uint32_t last = h2::rd<uint32_t>(p, 4);
    p += 4;
    h2::wr<uint32_t>(t, 0x4B, last);
    return (uint32_t)(p - src) + 4;
}

} // namespace h2::impl
