// FUN_0059c6a0 -- 0x0059C6A0 (timeslicing.h) -- step a 3D grid walker by a signed 16-bit step vector and re-locate its cell in the
// owner's octree-like node table.
//
//   uint32_t __thiscall FUN_0059c6a0(void* this, const int16_t* step);   // RET 4; EAX = (this & 0xFFFF0000) | new word this+0x16
//
// Fields of this (all unaligned, 16-bit unless named): +0x00 owner T (dword), +0x12 level (dword), +0x16 cell index, +0x18/+0x1A/+0x1C
// position x/y/z, +0x20 node-table kind (byte: 1 or 2), +0x21/+0x25/+0x29 per-axis scale words.
// Owner T: +0x37 depth (dword), +0x53 node table (dword, 0x16-byte nodes: word parent at +4, 8 word children at +6), +0x59 second table
// (dword, 12-byte records with a node index word at +4).
//   d = T.depth - this.level ; s1 = (d + 2) & 0xFF ; s2 = (d - 1) & 0xFF   (x86 masks both to 5 bits; 16-bit SHR)
//   X = x >> s1, Y = y >> s1, Z = z >> s2 ; cx = step[0] + X, di = step[1] + Y, dz = step[2] + Z   (16-bit)
//   mask = ((dz ^ Z) | (di ^ Y) | (cx ^ X)) >> 1   (16-bit)
//   node = kind 1: table + 0x16 * table[cell].parent ; kind 2: table + 0x16 * second[cell].index   (any other kind: node 0, the original
//          then reads page 0: not driven)
//   climb one parent per set bit position of mask (n levels), then descend n levels choosing child ((cx>>k)&1 | ((di<<1)>>k)&2 | ((dz<<2)>>k)&4)
//   for k = n .. 1, and finally the k = 0 child: its index is the new cell (+0x16). Then x/y/z += scale * step (16-bit, imul).
// The original computes the masks with dword loads of word-sized frame slots; only their low words reach the result (checked bit by bit:
// every use is masked with 1, 2, 4 or truncated to 16 bits), so C++ 16-bit values are used here.
// EAX: the original keeps this in EAX for the whole body and ends with `mov ax,[eax+0x16]` (partial write): bits 16..31 = this.
//
// Verified in the function lab (tests/lab/FUN_0059c6a0.cpp), full EAX compared.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059c6a0(void* self, void* /*edx*/, const void* step) {
    uint8_t* T = static_cast<uint8_t*>(h2::rdp(self, 0));
    const uint32_t d = h2::rd<uint32_t>(T, 0x37) - h2::rd<uint32_t>(self, 0x12);
    const uint32_t s1 = (d + 2u) & 0x1Fu;
    const uint32_t s2 = (d - 1u) & 0x1Fu;
    const uint16_t X = static_cast<uint16_t>(static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x18)) >> s1);
    const uint16_t Y = static_cast<uint16_t>(static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x1A)) >> s1);
    const uint16_t Z = static_cast<uint16_t>(static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x1C)) >> s2);
    const uint16_t cx = static_cast<uint16_t>(h2::rd<uint16_t>(step, 0) + X);
    const uint16_t di = static_cast<uint16_t>(h2::rd<uint16_t>(step, 2) + Y);
    const uint16_t dz = static_cast<uint16_t>(h2::rd<uint16_t>(step, 4) + Z);
    uint16_t mask = static_cast<uint16_t>(static_cast<uint16_t>((dz ^ Z) | (di ^ Y) | (cx ^ X)) >> 1);

    const uint8_t kind = h2::rd<uint8_t>(self, 0x20);
    uint8_t* node = nullptr;
    if (kind == 1) {
        const uint32_t cell = h2::rd<uint16_t>(self, 0x16);
        uint8_t* table = static_cast<uint8_t*>(h2::rdp(T, 0x53));
        node = table + 0x16u * h2::rd<uint16_t>(table, cell * 0x16u + 4u);
    }
    if (kind == 2) {
        const uint32_t cell = h2::rd<uint16_t>(self, 0x16);
        uint8_t* second = static_cast<uint8_t*>(h2::rdp(T, 0x59));
        const uint32_t idx = h2::rd<uint16_t>(second, cell * 12u + 4u);
        node = static_cast<uint8_t*>(h2::rdp(T, 0x53)) + 0x16u * idx;
    }

    const uint32_t dz4 = static_cast<uint16_t>(dz << 2);
    const uint32_t di2 = static_cast<uint16_t>(di << 1);
    const uint32_t cxz = cx;
    if (mask != 0) {
        uint8_t* table = static_cast<uint8_t*>(h2::rdp(T, 0x53));
        uint32_t n = 0;
        do {                                                   // climb one level per remaining mask bit
            node = table + 0x16u * h2::rd<uint16_t>(node, 4);
            mask = static_cast<uint16_t>(mask >> 1);
            ++n;
        } while (mask != 0);
        for (; n != 0; --n) {                                  // descend again along the new coordinates' bits n .. 1
            const uint32_t k = n & 0xFFu;
            const uint32_t child = ((cxz >> k) & 1u) | ((di2 >> k) & 2u) | ((dz4 >> k) & 4u);
            node = table + 0x16u * h2::rd<uint16_t>(node, child * 2u + 6u);
        }
    }
    const uint32_t child0 = (dz4 & 4u) | (di2 & 2u) | (cxz & 1u);
    const uint16_t cell = h2::rd<uint16_t>(node, child0 * 2u + 6u);
    h2::wr<uint16_t>(self, 0x16, cell);
    h2::wr<uint16_t>(self, 0x18, static_cast<uint16_t>(h2::rd<uint16_t>(self, 0x18) + h2::rd<uint16_t>(self, 0x21) * h2::rd<uint16_t>(step, 0)));
    h2::wr<uint16_t>(self, 0x1A, static_cast<uint16_t>(h2::rd<uint16_t>(self, 0x1A) + h2::rd<uint16_t>(self, 0x25) * h2::rd<uint16_t>(step, 2)));
    h2::wr<uint16_t>(self, 0x1C, static_cast<uint16_t>(h2::rd<uint16_t>(self, 0x1C) + h2::rd<uint16_t>(self, 0x29) * h2::rd<uint16_t>(step, 4)));
    return (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) & 0xFFFF0000u) | h2::rd<uint16_t>(self, 0x16);
}

} // namespace h2::impl
