// FUN_0059c4d0 -- 0x0059C4D0 -- timeslicing.h (engine/pathfinder): move a cursor through the pathfinder's spatial tree by a 16-bit delta and refresh the cell it is in.
//
//   uint32_t __thiscall FUN_0059c4d0(void* this, const uint16_t* delta);   // ECX = this (read first: `mov edx,ecx`), one stack argument, RET 4
//
// this: +0 the tree object (map), +0x16 word = the current cell (an index into map[0x59], 12-byte records), +0x18 / +0x1A / +0x1C words = the position x, y, z.
//   n = pos + delta (16-bit per axis);  diff = (((y ^ ny) | (x ^ nx)) >> 3) | (z ^ nz)   (16-bit; the axes are scaled differently)
//   if (diff) {                                   // the cell may change: climb from the cell's node to the common ancestor, then descend to the new leaf
//       nodes = map[0x53] (0x16-byte nodes: +4 parent word, +6 eight child words);  node = nodes + rec[cell].w4 * 0x16;
//       a = ny >> 2;  b = nz << 2 (16-bit);  c = nx >> 3;  levels = 0;
//       for (d = diff >> 1; d; d >>= 1) { node = nodes + node.parent * 0x16; ++levels; }
//       for (s = levels; s; --s) node = nodes + node.child[((a >> s) & 2) | ((c >> s) & 1) | ((b >> s) & 4)] * 0x16;
//       this[0x16] = node.child[(a & 2) | (b & 4) | (c & 1)];
//   }
//   x += delta[0];  y += delta[1];  z += delta[2];   (word adds into this, delta re-read)
//   r = map[0x59] + this[0x16] * 12;  if (r.w6 == 0) { this[0x16] = 0; return (map & 0xFFFF0000); }
//   then test the cell's occupancy bits: rows = map[0x47];  bit = (y & 7) + rows * 8 ... (see below): walks `rows` dwords of map[0x71] backwards (stride 8 bytes),
//   collecting bit (dword >> sh) & 1; when rows <= 0 or every bit is 0: this[0x16] = 0.
//   return (p & 0xFFFF0000) | this[0x16]          // AX = the cell; bits 16..31 = the high half of the last bitmap pointer p (the original's EAX)
//
// EAX: the original writes only AX at its two rets (`xor ax,ax` / `mov ax,[edx+0x16]`); bits 16..31 are those of the pointer last held in EAX (map on the first exit, the
// bitmap pointer on the second), reproduced exactly. The caller's EAX is read at 0x0059C507 (`xor eax,[esp+0x1e]` after `mov ax,[edx+0x1a]`: a partial-register input),
// but its high half only reaches the local [esp+0x10] (stored at 0x0059C529, overwritten at 0x0059C59D before any read, never read on the other path) and EAX, which is
// overwritten by `mov eax,[edx]` (0x0059C533 / 0x0059C613) on every path: it is NOT observable, so no entryEax and no naked stretch. The same holds for the uninitialised
// frame word [esp+0x22] (high half of the dword reads at 0x0059C514 / 0x0059C5D2: masked away with `and ecx,4`, and only into ESI's unused high half before that).
// pad 0x0059C56B(1, nop) and 0x0059C56C(4, lea esp,[esp]): executed by the original on the way into the parent loop; not reproduced (pad 0x0059C56B(1, executed),
// pad 0x0059C56C(4, executed)). The `test esi,esi ; jz` at 0x0059C582 is never taken (the loop above it ran at least once), its bytes do execute.
// No calls, no globals. Verified in tests/lab/FUN_0059c4d0.cpp at FNLAB_PC=24 and 53.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059c4d0(void* self, void* /*edx*/, const void* delta) {
    const uint16_t x0 = h2::rd<uint16_t>(self, 0x18), y0 = h2::rd<uint16_t>(self, 0x1A), z0 = h2::rd<uint16_t>(self, 0x1C);
    const uint16_t ny = (uint16_t)(h2::rd<uint16_t>(delta, 2) + y0);
    const uint16_t nz = (uint16_t)(h2::rd<uint16_t>(delta, 4) + z0);
    const uint16_t nx = (uint16_t)(h2::rd<uint16_t>(delta, 0) + x0);
    uint16_t diff = (uint16_t)((uint16_t)((y0 ^ ny) | (x0 ^ nx)) >> 3);
    diff = (uint16_t)(diff | (uint16_t)(z0 ^ nz));
    if (diff != 0) {
        const uint8_t* const map = (const uint8_t*)h2::rdp(self, 0);
        const uintptr_t nodes = h2::rd<uint32_t>(map, 0x53);
        const uint32_t cell = h2::rd<uint16_t>(self, 0x16);
        const uintptr_t recs = h2::rd<uint32_t>(map, 0x59);
        const uint32_t a = (uint16_t)(ny >> 2);
        const uint32_t b = (uint16_t)(nz << 2);
        uintptr_t node = (uintptr_t)h2::rd<uint16_t>((const void*)recs, cell * 12 + 4) * 0x16 + nodes;
        const uint32_t cx = (uint16_t)(nx >> 3);
        uint32_t levels = 0;
        for (uint16_t d = (uint16_t)(diff >> 1); d != 0; d = (uint16_t)(d >> 1)) {
            node = (uintptr_t)h2::rd<uint16_t>((const void*)node, 4) * 0x16 + nodes;
            ++levels;
        }
        for (uint32_t s = levels; s != 0; --s) {
            const uint32_t ch = ((a >> s) & 2) | ((cx >> s) & 1) | ((b >> s) & 4);
            node = (uintptr_t)h2::rd<uint16_t>((const void*)node, ch * 2 + 6) * 0x16 + nodes;
        }
        const uint32_t ch = (a & 2) | (b & 4) | (cx & 1);
        h2::wr<uint16_t>(self, 0x16, h2::rd<uint16_t>((const void*)node, ch * 2 + 6));
    }
    h2::wr<uint16_t>(self, 0x18, (uint16_t)(h2::rd<uint16_t>(self, 0x18) + h2::rd<uint16_t>(delta, 0)));
    h2::wr<uint16_t>(self, 0x1A, (uint16_t)(h2::rd<uint16_t>(self, 0x1A) + h2::rd<uint16_t>(delta, 2)));
    h2::wr<uint16_t>(self, 0x1C, (uint16_t)(h2::rd<uint16_t>(self, 0x1C) + h2::rd<uint16_t>(delta, 4)));
    const uint32_t cell = h2::rd<uint16_t>(self, 0x16);
    const uint8_t* const map = (const uint8_t*)h2::rdp(self, 0);
    const uintptr_t rec = h2::rd<uint32_t>(map, 0x59) + cell * 12;
    const uint32_t occ = h2::rd<uint16_t>((const void*)rec, 6);
    if (occ == 0) {
        h2::wr<uint16_t>(self, 0x16, 0);
        return (uint32_t)(uintptr_t)map & 0xFFFF0000u;
    }
    const int32_t rows = h2::rd<int32_t>(map, 0x47);
    const uint32_t ylo = h2::rd<uint8_t>(self, 0x1A) & 7u;
    const uint32_t xlo = h2::rd<uint8_t>(self, 0x18) & 7u;
    const int32_t bit = (int32_t)(xlo + (ylo + (uint32_t)rows * 8u) * 8u - 0x40u);
    const uint32_t idx = (uint32_t)h2::rd<uint16_t>(map, 0x29) * occ + (uint32_t)(bit >> 5);
    const uint32_t sh = (uint32_t)bit & 0x1Fu;
    uintptr_t p = h2::rd<uint32_t>(map, 0x71) + idx * 4;
    if ((int32_t)((uint32_t)rows - 1u) < 0) {
        h2::wr<uint16_t>(self, 0x16, 0);
    } else {
        uint32_t bits = 0;
        for (uint32_t k = (uint32_t)rows; k != 0; --k) {
            const uint32_t v = (uint32_t)(h2::rd<int32_t>((const void*)p, 0) >> sh);
            bits += bits;
            p -= 8;
            bits |= v & 1u;
        }
        if (bits == 0) h2::wr<uint16_t>(self, 0x16, 0);
    }
    return ((uint32_t)p & 0xFFFF0000u) | h2::rd<uint16_t>(self, 0x16);
}

} // namespace h2::impl
