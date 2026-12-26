// CQuadtree::AddMinMax -- 0x005C7920 -- adds a box (integer min x/y/z, max x/y/z) to the tree: a box with any coordinate
// outside [0, 0x10000) is shifted so that its max becomes 0xFFFF on every axis (the argument slots are rewritten); then
// the level is 15 - 0x005C83B0(largest extent) (15 when the largest extent is <= 1), a node is allocated by 0x005C78E0(tag),
// its six 16-bit coordinates set, and 0x005C7360 (on this->0x00) inserts it from a 7-dword descriptor on the stack
// { this+4, node, 0, level, centre x, centre y, centre z }; finally the dword at this+0x19 is incremented.
//
//   CQuadtreeNode* __thiscall CQuadtree_AddMinMax_005C7920(CQuadtree* this, int x0, int y0, int z0, int x1, int y1, int z1,
//                                                          uint32_t tag);                       // RET 0x1C
//
// EAX at return: the node returned by 0x005C78E0 (written in full by that callee: `xor eax,eax` or the allocator result).
// Callees: 0x005C83B0 takes its input in ECX (highest set bit index, writes all of EAX, RET 0, reads no stack);
// 0x005C78E0 RET 4 (one stack argument; ECX = this at the call); 0x005C7360 __thiscall RET 4.
// Writes own arg slot: the original rewrites its x0..z1 slots on the clamping path (RET 0x1C, callee pops; not observable).
// Verified in the function lab (tests/lab/CQuadtree_AddMinMax_005C7920.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline bool InRange(int32_t v) { return v >= 0 && v < 0x10000; }
} // namespace

uint32_t __fastcall CQuadtree_AddMinMax_005C7920(void* self, void* /*edx*/, int32_t x0, int32_t y0, int32_t z0, int32_t x1,
                                                 int32_t y1, int32_t z1, uint32_t tag) {
    if (!(InRange(x0) && InRange(x1) && InRange(y0) && InRange(y1) && InRange(z0) && InRange(z1))) {
        x0 = (int32_t)((uint32_t)x0 + (0xFFFFu - (uint32_t)x1));
        y0 = (int32_t)((uint32_t)y0 + (0xFFFFu - (uint32_t)y1));
        z0 = (int32_t)((uint32_t)z0 + (0xFFFFu - (uint32_t)z1));
        x1 = y1 = z1 = 0xFFFF;
    }
    const int32_t sx = (int32_t)((uint32_t)x1 - (uint32_t)x0 + 1u);
    const int32_t sy = (int32_t)((uint32_t)y1 - (uint32_t)y0 + 1u);
    const int32_t sz = (int32_t)((uint32_t)z1 - (uint32_t)z0 + 1u);
    const uint32_t cx = (uint32_t)(sx >> 1) + (uint32_t)x0;
    const uint32_t cy = (uint32_t)(sy >> 1) + (uint32_t)y0;
    const uint32_t cz = (uint32_t)(sz >> 1) + (uint32_t)z0;
    int32_t m;
    if (sx > sy) m = (sx > sz) ? sx : sz;
    else m = (sy > sz) ? sy : sz;
    uint32_t level = 15u;
    if (m > 1) level = 15u - h2::callThis<uint32_t>(0x005C83B0u, (void*)(uintptr_t)(uint32_t)m);   // ECX = largest extent
    void* node = (void*)(uintptr_t)h2::callThis<uint32_t>(0x005C78E0u, self, tag);
    h2::wr<uint16_t>(node, 0x10, (uint16_t)z0);
    h2::wr<uint16_t>(node, 0x0C, (uint16_t)x0);
    h2::wr<uint16_t>(node, 0x0E, (uint16_t)y0);
    h2::wr<uint16_t>(node, 0x16, (uint16_t)z1);
    h2::wr<uint16_t>(node, 0x12, (uint16_t)x1);
    h2::wr<uint16_t>(node, 0x14, (uint16_t)y1);
    uint32_t desc[7];                                       // the original's frame room for it: [esp+0x18..0x33], 28 bytes
    desc[0] = (uint32_t)(uintptr_t)self + 4u;
    desc[1] = (uint32_t)(uintptr_t)node;
    desc[2] = 0u;
    desc[3] = level;
    desc[4] = cx;
    desc[5] = cy;
    desc[6] = cz;
    h2::callThis<uint32_t>(0x005C7360u, h2::rdp(self, 0x00), desc);
    h2::wr<uint32_t>(self, 0x19, h2::rd<uint32_t>(self, 0x19) + 1u);
    return (uint32_t)(uintptr_t)node;
}

} // namespace h2::impl
