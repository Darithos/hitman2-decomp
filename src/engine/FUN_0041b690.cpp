// FUN_0041b690 -- 0x0041B690 -- sysmemps2new.cpp: allocates a guarded memory block of a1 bytes for the debug memory manager and links it at the tail of the manager's block list.
//   this: [+0x18] first block, [+0x1C] last block, [+0x30] byte "use pool", [+0x31] (unaligned dword) the pool object.   this->vf57() (+0xE4, no args: lock) ... this->vf56() (+0xE0, no args: unlock)
//   blk = ![this+0x30] ? 0x005A0D7B(a1 + 0x24) (cdecl, 1 arg: the CRT allocator) : 0x005B9C80([this+0x31], a1 + 0x24) (thiscall on the pool, 1 arg, RET 4);   [blk+0x18] = a1 | (pool ? 0xC0000000 : 0x80000000)
//   [blk+4] = last;  [blk] = 0;   if (last) [last] = blk; else [this+0x18] = blk;   [this+0x1C] = blk;
//   fill the a1 payload bytes at blk+0x20 with 0xED (dwords, then the remaining 0..3 bytes);   dword [blk+0x20+a1] = 0x87654321 (the guard);   [blk+0xC] = 0; [blk+8] = 0; [blk+0x14] = 1; [blk+0x1C] = 0
//   0x0041ACA0(this, blk+0x20) (thiscall-style, 1 arg, RET 4: registers the block);   if (prev = [blk+4]) 0x0041ACA0(this, prev+0x20)       (re-registers the previous block)
//   return blk + 0x20
//
//   uint32_t __thiscall FUN_0041b690(void* this, uint32_t a1);   // RET 4
//   EAX AT THE RET: blk + 0x20 (`mov eax,ebx`).
//   No globals. Direct calls via h2::callCdecl / callThis (0x005A0D7B reads its stack; 0x005B9C80 and 0x0041ACA0 read ECX / the stack first, none reads EDX; the original rewrites EDX before every use after a call). receiver unknown slots 57 / 56.
// Verified in the function lab (tests/lab/FUN_0041b690.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0041b690(void* self, void* /*edx*/, uint32_t a1) {
    h2::vcall<uint32_t>(self, 57);
    void* blk;
    if (h2::rd<uint8_t>(self, 0x30) == 0) {
        blk = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callCdecl<uint32_t>(0x005A0D7B, a1 + 0x24u)));
        h2::wr<uint32_t>(blk, 0x18, a1 | 0x80000000u);
    } else {
        blk = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x005B9C80, h2::rdp(self, 0x31), a1 + 0x24u)));
        h2::wr<uint32_t>(blk, 0x18, a1 | 0xC0000000u);
    }
    const uint32_t last = h2::rd<uint32_t>(self, 0x1C);
    h2::wr<uint32_t>(blk, 0x04, last);
    h2::wr<uint32_t>(blk, 0x00, 0);
    if (last != 0) h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(last)), 0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(blk)));
    else h2::wr<uint32_t>(self, 0x18, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(blk)));
    h2::wr<uint32_t>(self, 0x1C, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(blk)));
    uint8_t* const payload = static_cast<uint8_t*>(blk) + 0x20;
    for (uint32_t i = 0; i < a1; ++i) payload[i] = 0xED;
    h2::wr<uint32_t>(payload, a1, 0x87654321u);
    h2::wr<uint32_t>(blk, 0x0C, 0);
    h2::wr<uint32_t>(blk, 0x08, 0);
    h2::wr<uint32_t>(blk, 0x14, 1);
    h2::wr<uint32_t>(blk, 0x1C, 0);
    const uint32_t pl = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(payload));
    h2::callThis<uint32_t>(0x0041ACA0, self, pl);
    const uint32_t prev = h2::rd<uint32_t>(blk, 0x04);
    if (prev != 0) h2::callThis<uint32_t>(0x0041ACA0, self, prev + 0x20u);
    h2::vcall<uint32_t>(self, 56);
    return pl;
}

} // namespace h2::impl
