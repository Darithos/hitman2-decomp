// FUN_005c7360 -- 0x005C7360 -- quadtree.cpp: descends the quadtree from cell `this` towards the item's depth, creating missing child cells on the way, and links the item node into the cell it ends in.
//
//   uint32_t __thiscall FUN_005c7360(void* this, void* ctx);   // RET 4
//
//   ctx: [+0] the grid object (base [+0], cell pool: current [+0x10] / limit [+8], cell stride [+0xC]; pool iterator 0x005C1BC0), [+4] the item node, [+8] current depth, [+0xC] target depth,
//        [+0x10] x, [+0x18] y (both consumed bit by bit).    cell: word [+0] parent index, words [+2 .. +8] the four child indices, word [+0xA] depth, dword [+0xC] head of the item list.
//   while (depth != target) {
//       ++depth;  mask = (0x10000 >> (depth & 31)) - 1;
//       q = ((x & ~mask) != 0) | (((y & ~mask) != 0) ? 2 : 0);   x &= mask;  y &= mask;                // quadrant of this level, both coordinates stored back
//       if (child word [cell + 2 + q*2] == 0) {
//           if (grid.[+0x10] == grid.[+8]) -> link the item into this cell (pool exhausted)             // EAX = the cell's list head, re-read after the store
//           nc = grid->0x005C1BC0(&idx)  (thiscall, 1 arg, RET 4; the original passes the address of its own argument slot as the out pointer);   child word = (u16)idx;
//           nc.[0] = cell ? (cell - base) / stride : 0;   nc.[0xA] = cell ? cell.[0xA] + 1 : 0;   nc.[0xC] = 0;   nc words [2], [4], [6], [8] = 0;
//       }
//       cell = base + stride * child word;
//   }
//   link the item into `cell`:  head = cell.[0xC];  if (head) head.[4] = item;  item.[0] = cell.[0xC];  item.[4] = 0;  cell.[0xC] = item;  item.[0x18] = cell;   return head;
// EAX = the cell's list head read BEFORE the insertion (0 or a pointer), on both exits (the pool-exhausted exit re-reads it: same value unless head+4 aliases cell+0xC). No call result reaches EAX.
// Convention: ECX = this (moved to EBX first), one stack argument, RET 4; callers AddMinMax 0x005C7A95 and Move 0x005C7F93. No virtual calls, no globals.
// `cell == 0` is kept as in the original (the new cell's parent index / depth are zeroed for a null parent) but cannot be driven: the original has dereferenced [cell + q*2 + 2] before that point (page 0).
// cov_waiver +0x85 (0x005C73E5 mov word [ecx],ax) and +0x88 (0x005C73E8 mov word [ecx+0xa],ax): the `cmp ebx,eax(0)` at 0x005C73E1 is reached only after `cmp word [ebx+esi*2+2],0` dereferenced EBX, so EBX != 0
// and the following jnz is always taken; the null-parent stores are dead (a null cell would have faulted at 0x005C73B1).
// Filler: none. Verified in the function lab (tests/lab/FUN_005c7360.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005c7360(void* self, void* /*edx*/, void* ctx) {
    uint8_t* cell = static_cast<uint8_t*>(self);
    uint8_t* const c = static_cast<uint8_t*>(ctx);
    bool exhausted = false;
    int depth = rd<int>(c, 8);
    if (depth != rd<int>(c, 0xC)) {
        do {
            ++depth;
            wr<int>(c, 8, depth);
            const uint32_t x = rd<uint32_t>(c, 0x10);
            const uint32_t y = rd<uint32_t>(c, 0x18);
            const uint32_t mask = static_cast<uint32_t>((0x10000 >> (depth & 31)) - 1);
            const uint32_t q = ((x & ~mask) != 0u ? 1u : 0u) | ((y & ~mask) != 0u ? 2u : 0u);
            wr<uint32_t>(c, 0x10, x & mask);
            wr<uint32_t>(c, 0x18, y & mask);
            if (rd<uint16_t>(cell, 2 + q * 2) == 0) {
                uint8_t* const grid = static_cast<uint8_t*>(rdp(c, 0));
                if (rd<uint32_t>(grid, 0x10) == rd<uint32_t>(grid, 8)) { exhausted = true; break; }
                uint32_t idx = 0;
                uint8_t* const nc = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(callThis<uint32_t>(0x005C1BC0, grid, &idx)));
                wr<uint16_t>(cell, 2 + q * 2, static_cast<uint16_t>(idx));
                const uint8_t* const g2 = static_cast<const uint8_t*>(rdp(c, 0));
                if (cell != nullptr) {
                    wr<uint16_t>(nc, 0, static_cast<uint16_t>((static_cast<uint32_t>(reinterpret_cast<uintptr_t>(cell)) - rd<uint32_t>(g2, 0)) / rd<uint32_t>(g2, 0xC)));
                    wr<uint16_t>(nc, 0xA, static_cast<uint16_t>(rd<uint16_t>(cell, 0xA) + 1));
                } else {
                    wr<uint16_t>(nc, 0, 0);
                    wr<uint16_t>(nc, 0xA, 0);
                }
                wr<uint32_t>(nc, 0xC, 0u);
                wr<uint16_t>(nc, 2, 0);
                wr<uint16_t>(nc, 4, 0);
                wr<uint16_t>(nc, 6, 0);
                wr<uint16_t>(nc, 8, 0);
            }
            const uint32_t child = rd<uint16_t>(cell, 2 + q * 2);
            const uint8_t* const g = static_cast<const uint8_t*>(rdp(c, 0));
            cell = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(rd<uint32_t>(g, 0xC) * child + rd<uint32_t>(g, 0)));
        } while (rd<int>(c, 8) != rd<int>(c, 0xC));
    }
    uint8_t* const item = static_cast<uint8_t*>(rdp(c, 4));
    const uint32_t itemp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(item));
    uint32_t head = rd<uint32_t>(cell, 0xC);
    if (head != 0u) wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(head)), 4, itemp);
    if (exhausted) head = rd<uint32_t>(cell, 0xC);                 // the pool-exhausted exit re-reads the head into EAX after the store
    wr<uint32_t>(item, 0, rd<uint32_t>(cell, 0xC));
    wr<uint32_t>(item, 4, 0u);
    wr<uint32_t>(cell, 0xC, itemp);
    wr<uint32_t>(item, 0x18, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(cell)));
    return head;
}

} // namespace h2::impl
