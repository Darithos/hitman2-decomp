// CQuadtree::Move -- 0x005C7AC0 -- quadtree.cpp: moves an object (CQuadtreeObj) to a new integer box and re-files it in the tree.
//
//   uint32_t __thiscall CQuadtree_Move_005C7AC0(CQuadtree* this, CQuadtreeObj* obj, int* pMin, int* pMax);   // RET 0xC
//
//   tree:  [+0] root cell, [+4] the cell pool (pool+0 = base, pool+0xC = cell stride; 0x005C1BC0 allocates, 0x005C1C00 frees).
//   cell:  word [+0] parent index, words [+2..+8] the four child indices, word/byte [+0xA] depth, dword [+0xC] head of the object list.
//   obj:   [+0] next, [+4] prev (prev's dword 0 is its `next`), words [+0xC..+0x16] minX minY minZ maxX maxY maxZ, [+0x18] its cell.
//
//   pMin[i] < 0 -> 0;  pMax[i] > 0xFFFF -> 0xFFFF (the caller's arrays are rewritten);  s = pMax - pMin + 1 per axis;
//   old centre x / z from the old words, then the six words are replaced; size = max(sx, sy, sz); new centre cx = minX + (sx >> 1), cz = minZ + (sz >> 1);
//   cell = 0x10000 >> (depth byte & 31);
//   (C) size > cell or size < cell / 2: unlink obj, free its cell when it became an empty leaf (inline DeleteEmpty: clear the parent's child word, 0x005C72D0 on the
//       parent, 0x005C1C00 frees the cell), then 0x005C7360 on the root re-adds it from the descriptor { pool, obj, 0, 15 - 0x005C83B0(size) (15 for size <= 1), cx, 0, cz }.
//   the new centre is still in the old cell's square: nothing changes, EAX = cell.
//   (A) the new centre is in the parent's 2*cell square: unlink obj, free its cell when it became an empty leaf without the parent recursion (DeleteEmptySingle), then
//       link obj into the parent's child of quadrant q = (cz & cell ? 2 : 0) + (cx & cell ? 1 : 0) (allocated by 0x005C1BC0 and initialised when missing).
//   (B) otherwise as (C).
//
//   EAX AT THE RET: (A) the head of the target cell's list read before obj was linked in (0 for a fresh cell); the "same cell" exit: `cell`; (B)/(C): the result of
//   0x005C7360 (that callee writes all of EAX on every path: it returns the list head it reads; see src/engine/FUN_005c7360.cpp). No virtual calls, no globals, no x87.
//   Callees: 0x005C1BC0 / 0x005C1C00 / 0x005C72D0 / 0x005C7360 __thiscall RET 4; 0x005C83B0 takes ECX, RET 0, writes all of EAX.
//   Path (A) passes 0x005C1BC0 the address of its OWN argument slot (pMin's, [esp+0x54] in the original) as the out pointer (rule (bb)): `&pMin` here, the same slot.
//   Writes own arg slots: the original spills into all three of its argument slots (RET 0xC, callee pops: not observable); we only write pMin's slot through 0x005C1BC0.
//   Paths (A) and (B) re-read the pool base / stride from memory in the DeleteEmpty loop, path (C) reads them once: kept so.
//   A null parent cell (pool base 0 and parent index 0) faults in the original at 0x005C7D36 before the null-parent stores 0x005C7D6A / 0x005C7D6D: kept, not driven.
// Verified in the function lab (tests/lab/CQuadtree_Move_005C7AC0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// Unlink obj from the list whose head lives at node+0xC.
inline void CQuadtree_Move_7AC0_Detach(void* obj, void* node) {
    void* const prev = h2::rdp(obj, 4);
    if (prev) h2::wr<uint32_t>(prev, 0, h2::rd<uint32_t>(obj, 0));
    else h2::wr<uint32_t>(node, 0xC, h2::rd<uint32_t>(obj, 0));
    void* const next = h2::rdp(obj, 0);
    if (next) h2::wr<uint32_t>(next, 4, h2::rd<uint32_t>(obj, 4));
}
// The cell has a parent, an empty list and no children.
inline bool CQuadtree_Move_7AC0_EmptyLeaf(const void* n, uint16_t pid) {
    if (pid == 0 || h2::rd<uint32_t>(n, 0xC) != 0) return false;
    for (uint32_t i = 0; i < 4; ++i)
        if (h2::rd<uint16_t>(n, 2 + 2 * i) != 0) return false;
    return true;
}
inline int32_t CQuadtree_Move_7AC0_Max3(int32_t a, int32_t b, int32_t c) {
    if (a > b) return (a > c) ? a : c;
    return (b > c) ? b : c;
}
} // namespace

// __declspec(safebuffers): without it /GS copies the address-taken pointer parameter pMin into a local ("vulnerable parameter" shadow) and `&pMin`
// would be that local, not the argument slot (checked in the compiled object). The original has no cookie either.
__declspec(safebuffers)
uint32_t __fastcall CQuadtree_Move_005C7AC0(void* self, void* /*edx*/, void* obj, int32_t* pMin, int32_t* pMax) {
    for (uint32_t i = 0; i < 3; ++i)
        if (h2::rd<int32_t>(pMin, 4 * i) < 0) h2::wr<int32_t>(pMin, 4 * i, 0);
    for (uint32_t i = 0; i < 3; ++i)
        if (h2::rd<int32_t>(pMax, 4 * i) >= 0x10000) h2::wr<int32_t>(pMax, 4 * i, 0xFFFF);

    const int32_t sx = h2::rd<int32_t>(pMax, 0) - h2::rd<int32_t>(pMin, 0) + 1;
    const int32_t sy = h2::rd<int32_t>(pMax, 4) - h2::rd<int32_t>(pMin, 4) + 1;
    const int32_t sz = h2::rd<int32_t>(pMax, 8) - h2::rd<int32_t>(pMin, 8) + 1;
    const uint32_t oldMinX = h2::rd<uint16_t>(obj, 0x0C);
    const uint32_t oldMinZ = h2::rd<uint16_t>(obj, 0x10);
    const int32_t halfX = (int32_t)((uint32_t)h2::rd<uint16_t>(obj, 0x12) - oldMinX + 1u) >> 1;
    const int32_t halfZ = (int32_t)((uint32_t)h2::rd<uint16_t>(obj, 0x16) - oldMinZ + 1u) >> 1;
    const uint32_t oldCx = (uint32_t)halfX + h2::rd<uint16_t>(obj, 0x0C);
    const uint32_t oldCz = (uint32_t)halfZ + h2::rd<uint16_t>(obj, 0x10);
    h2::wr<uint16_t>(obj, 0x0C, h2::rd<uint16_t>(pMin, 0));
    h2::wr<uint16_t>(obj, 0x0E, h2::rd<uint16_t>(pMin, 4));
    h2::wr<uint16_t>(obj, 0x10, h2::rd<uint16_t>(pMin, 8));
    h2::wr<uint16_t>(obj, 0x12, h2::rd<uint16_t>(pMax, 0));
    h2::wr<uint16_t>(obj, 0x14, h2::rd<uint16_t>(pMax, 4));
    h2::wr<uint16_t>(obj, 0x16, h2::rd<uint16_t>(pMax, 8));

    const int32_t size = CQuadtree_Move_7AC0_Max3(sx, sy, sz);
    const int32_t cx = (int32_t)((uint32_t)h2::rd<uint16_t>(obj, 0x0C) + (uint32_t)(sx >> 1));
    void* const node = h2::rdp(obj, 0x18);
    const int32_t cz = (int32_t)((uint32_t)h2::rd<uint16_t>(obj, 0x10) + (uint32_t)(sz >> 1));
    const int32_t cell = 0x10000 >> (h2::rd<uint8_t>(node, 0x0A) & 31);
    uint8_t* const pool = static_cast<uint8_t*>(self) + 4;

    bool reread = true;   // path (B): the DeleteEmpty loop re-reads the pool fields; path (C) reads them once
    if (size <= cell && size >= (cell >> 1)) {
        const uint32_t m1 = ~(uint32_t)(cell - 1);
        const uint32_t mz1 = m1 & oldCz, mx1 = m1 & oldCx;
        if (cx >= (int32_t)mx1 && cx < (int32_t)(mx1 + (uint32_t)cell) && cz >= (int32_t)mz1 && cz < (int32_t)(mz1 + (uint32_t)cell))
            return (uint32_t)cell;                                       // still in the same cell

        const uint32_t nodePid = h2::rd<uint16_t>(node, 0);
        uint8_t* const parent = (uint8_t*)(uintptr_t)(nodePid * h2::rd<uint32_t>(self, 0x10) + h2::rd<uint32_t>(pool, 0));
        const uint32_t m2 = ~(uint32_t)(2 * cell - 1);
        const uint32_t mx2 = m2 & oldCx, mz2 = m2 & oldCz;
        if (cx >= (int32_t)mx2 && cx < (int32_t)(mx2 + 2u * (uint32_t)cell) && cz >= (int32_t)mz2 &&
            cz < (int32_t)(mz2 + 2u * (uint32_t)cell)) {
            // (A) move into a sibling cell under the same parent
            const uint32_t q = (((uint32_t)cell & (uint32_t)cz) ? 2u : 0u) + (((uint32_t)cell & (uint32_t)cx) ? 1u : 0u);
            CQuadtree_Move_7AC0_Detach(obj, node);
            void* const n2 = h2::rdp(obj, 0x18);
            const uint16_t pid = h2::rd<uint16_t>(n2, 0);
            if (CQuadtree_Move_7AC0_EmptyLeaf(n2, pid)) {                // DeleteEmptySingle
                uint8_t* const pp = (uint8_t*)(uintptr_t)((uint32_t)pid * h2::rd<uint32_t>(pool, 0xC) + h2::rd<uint32_t>(pool, 0));
                for (uint32_t i = 0; i < 4; ++i) {
                    const uint32_t cand = (uint32_t)h2::rd<uint16_t>(pp, 2 + 2 * i) * h2::rd<uint32_t>(pool, 0xC) + h2::rd<uint32_t>(pool, 0);
                    if (cand == (uint32_t)(uintptr_t)n2) {
                        h2::wr<uint16_t>(pp, 2 + 2 * i, 0);
                        h2::callThis<uint32_t>(0x005C1C00u, pool, n2);
                        break;
                    }
                }
            }
            uint8_t* child;
            const uint16_t ch = h2::rd<uint16_t>(parent, 2 + 2 * q);
            if (ch != 0) {
                child = (uint8_t*)(uintptr_t)(h2::rd<uint32_t>(pool, 0xC) * (uint32_t)ch + h2::rd<uint32_t>(pool, 0));
            } else {
                // out pointer = this function's own pMin argument slot, as in the original (rule (bb))
                child = (uint8_t*)(uintptr_t)h2::callThis<uint32_t>(0x005C1BC0u, pool, (void*)&pMin);
                h2::wr<uint16_t>(parent, 2 + 2 * q, *reinterpret_cast<volatile uint16_t*>(&pMin));
                if (parent == nullptr) {
                    h2::wr<uint16_t>(child, 0x0, 0);
                    h2::wr<uint16_t>(child, 0xA, 0);
                } else {
                    const uint32_t base = h2::rd<uint32_t>(pool, 0);
                    h2::wr<uint16_t>(child, 0x0, (uint16_t)(((uint32_t)(uintptr_t)parent - base) / h2::rd<uint32_t>(pool, 0xC)));
                    h2::wr<uint16_t>(child, 0xA, (uint16_t)(h2::rd<uint16_t>(parent, 0xA) + 1));
                }
                h2::wr<uint32_t>(child, 0xC, 0);
                h2::wr<uint16_t>(child, 0x2, 0);
                h2::wr<uint16_t>(child, 0x4, 0);
                h2::wr<uint16_t>(child, 0x6, 0);
                h2::wr<uint16_t>(child, 0x8, 0);
            }
            const uint32_t head = h2::rd<uint32_t>(child, 0xC);
            if (head) h2::wr<uint32_t>((void*)(uintptr_t)head, 4, (uint32_t)(uintptr_t)obj);
            h2::wr<uint32_t>(obj, 0, h2::rd<uint32_t>(child, 0xC));
            h2::wr<uint32_t>(obj, 4, 0);
            h2::wr<uint32_t>(child, 0xC, (uint32_t)(uintptr_t)obj);
            h2::wr<uint32_t>(obj, 0x18, (uint32_t)(uintptr_t)child);
            return head;
        }
    } else {
        reread = false;
    }

    // (B) / (C): unlink, DeleteEmpty, re-add from the root
    CQuadtree_Move_7AC0_Detach(obj, node);
    void* const n2 = h2::rdp(obj, 0x18);
    const uint16_t pid = h2::rd<uint16_t>(n2, 0);
    if (CQuadtree_Move_7AC0_EmptyLeaf(n2, pid)) {
        uint32_t stride = 0, base = 0;
        if (!reread) {
            stride = h2::rd<uint32_t>(self, 0x10);
            base = h2::rd<uint32_t>(self, 0x4);
        } else {
            stride = h2::rd<uint32_t>(pool, 0xC);
            base = h2::rd<uint32_t>(pool, 0);
        }
        uint8_t* const pp = (uint8_t*)(uintptr_t)((uint32_t)pid * stride + base);
        for (uint32_t i = 0; i < 4; ++i) {
            const uint32_t w = h2::rd<uint16_t>(pp, 2 + 2 * i);
            const uint32_t cand = reread ? w * h2::rd<uint32_t>(pool, 0xC) + h2::rd<uint32_t>(pool, 0) : w * stride + base;
            if (cand == (uint32_t)(uintptr_t)n2) {
                h2::wr<uint16_t>(pp, 2 + 2 * i, 0);
                h2::callThis<uint32_t>(0x005C72D0u, pp, pool);
                h2::callThis<uint32_t>(0x005C1C00u, pool, n2);
                break;
            }
        }
    }
    uint32_t depth = 15u;
    if (size > 1) depth = 15u - h2::callThis<uint32_t>(0x005C83B0u, (void*)(uintptr_t)(uint32_t)size);   // ECX = size
    uint32_t desc[7];   // the original's frame room for it: [esp+0x30..0x4B], 28 bytes
    desc[0] = (uint32_t)(uintptr_t)pool;
    desc[1] = (uint32_t)(uintptr_t)obj;
    desc[2] = 0u;
    desc[3] = depth;
    desc[4] = (uint32_t)cx;
    desc[5] = 0u;
    desc[6] = (uint32_t)cz;
    return h2::callThis<uint32_t>(0x005C7360u, h2::rdp(self, 0), desc);
}

} // namespace h2::impl
