// FUN_005c1a90 -- 0x005C1A90 -- dbread.cpp: set up a table of `count` 16-bit slots behind a header block and fill slot i with the value i (an index/permutation table of the stream reader).
// The block (header + payload) comes from the global allocator object [[0x006643CC]] (= [0x006A8C58], slot 1 = Alloc(size)), or from the CRT-level allocator 0x005A0D7B when that object is null.
//
//   uint32_t __thiscall FUN_005c1a90(void* this, uint32_t a, uint32_t elem, uint32_t m);       // RET 12 (three stack arguments, in push order a = [esp+4], elem = [esp+8], m = [esp+0xC]); EAX = the
//                                                                                              // final loop counter (0 when elem <= 0 signed, else elem as long as [this+8] is unchanged)
//
//   t = ((m - a) & (m - 1)) + a;  [this+0xC] = t;                         // `lea eax,[edi + edx]`
//   p = t * elem;  hdr = p + (p & 1);                                      // rounded up to an even number of bytes
//   [this+8] = elem;  [this+0x10] = 0;
//   size = hdr + elem * 2;
//   alloc = [[0x006643CC]];                                                // .rdata constant 0x006A8C58 -> the global holding the allocator object (read by h2::gp)
//   r = alloc ? alloc->vf001(size) : 0x005A0D7B(size & 0x1FFFFFFF);         // `call [edx+4]` (ECX = alloc, 1 stack arg) / cdecl `call 0x005A0D7B ; add esp,4`
//   [this] = r;  [this+4] = r + hdr;  byte [this+0x14] = 1;
//   for (i = 0; elem > 0 (signed) and i < [this+8] (signed, re-read); ++i) *(uint16_t*)(r + hdr + 2*i) = i;     // `jle` skips; the loop re-reads [this+8] every pass
//   return i (0 if the loop was executed by the original, not reproduced).
//
// Receiver of the vcall: a global object (class unknown: slot 1 of the allocator; the mock pops one argument). pad 0x005C1AFB(1 byte nop, executed by the original, not reproduced) and 0x005C1AFC(4 bytes lea esp,[esp], executed by the original, not reproduced).
// Global read: 0x006A8C58 through [0x006643CC] (a pointer global; declared in the lab test). The call result never reaches EAX (EAX is rebuilt by `xor eax,eax` and the loop).
// Verified in the function lab (tests/lab/FUN_005c1a90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005c1a90(void* self, void* /*edx*/, uint32_t a, uint32_t elem, uint32_t m) {
    const uint32_t t = ((m - a) & (m - 1u)) + a;
    h2::wr<uint32_t>(self, 0x0C, t);
    const uint32_t p = t * elem;
    const uint32_t hdr = p + (p & 1u);
    h2::wr<uint32_t>(self, 0x08, elem);
    h2::wr<uint32_t>(self, 0x10, 0u);
    const uint32_t size = hdr + elem * 2u;
    void* alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
    uint32_t r;
    if (alloc != nullptr) {
        r = h2::vcall<uint32_t>(alloc, 1, size);
    } else {
        r = h2::callCdecl<uint32_t>(0x005A0D7B, size & 0x1FFFFFFFu);
    }
    const uint32_t cnt = h2::rd<uint32_t>(self, 0x08);
    h2::wr<uint32_t>(self, 0x00, r);
    h2::wr<uint32_t>(self, 0x04, r + hdr);
    h2::wr<uint8_t>(self, 0x14, 1);
    uint32_t i = 0;
    if (static_cast<int32_t>(cnt) > 0) {
        uint32_t n;
        do {
            h2::wr<uint16_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(r + hdr)), 2u * i, static_cast<uint16_t>(i));
            n = h2::rd<uint32_t>(self, 0x08);
            ++i;
        } while (static_cast<int32_t>(i) < static_cast<int32_t>(n));
    }
    return i;
}

} // namespace h2::impl
