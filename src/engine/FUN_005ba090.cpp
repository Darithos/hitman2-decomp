// FUN_005ba090 -- 0x005BA090 -- iozip.cpp: carves `n` bytes off the END of the free heap block `blk` (mirror of FUN_005b9f80, which carves from the front). Returns the block that was cut off.
//
//   uint32_t __thiscall FUN_005ba090(void* this, void* blk, uint32_t n);   // RET 8; `this` = the heap object (two pool sub-objects at this+0x1CC / this+0x1EA)
//
//   diff = [blk+8] - n;
//   if (diff > 0x18) {                                    // blk keeps diff - 0x10 bytes, the last n bytes become the block `rest`
//       rest = blk + diff;  [blk+8] = diff - 0x10;  [rest+0xC] = diff - 0x10;  neg = -n;  [rest+8] = neg;
//       owner = (this+0x1CC)->vf2([blk+8], 0)            // slot 2, 2 args (+8); the original keeps the size in its own argument slot (the stack slot of `blk` is overwritten: writes own arg slot)
//       if (owner == 0) {                                 // take a recycled owner from the free stack, or make one
//           if ([this+0x1C4] != 0) owner = [this + (--[this+0x1C4])*4 + 0x34];
//           else { owner = [this+ [this+0xA12C]*4 + 0x952C]; ++[this+0xA12C];  node = [this+ [this+0x5624]*4 + 0x4624]; ++[this+0x5624];
//                  [node+0xC] = owner;  (this+0x1EA)->vf0(node) }                // slot 0, 1 arg
//           [owner+0xC] = diff - 0x10;  [owner+0x11] = 0;  (this+0x1CC)->vf0(owner);          // slot 0, 1 arg
//       }
//       [blk+0x10] = 0;  [blk+0x14] = [owner+0x11];  [owner+0x11] = blk;  if ([blk+0x14]) [[blk+0x14]+0x10] = blk;     // blk (the remainder) goes on the owner's list
//       [rest + n + 0x1C] = neg;   add = n;   result = rest;
//   } else { add = n + diff;  neg = -add;  [blk + add + 0x1C] = neg;   result = blk; }   // too small: the block keeps its whole size
//   [result+8] = neg;  [this] += add + 0x10;  byte [this+0x1E9] = 0;  [result+4] = [this+0x218];   return result;
// EAX = rest (big path) or blk (small path), loaded into EAX by `mov eax,edi` right before the pops; no call result reaches EAX.
// Convention: ECX = this (read first, EDX overwritten), two stack arguments, RET 8; the only caller is FUN_005b9c80 (005b9f1d). writes own arg slot (callee-pop convention, harmless).
// Pool sub-object slots as in the sibling FUN_005ba4d0 (slot 1 = +4 1 arg, slot 2 = +8 2 args); slot 0 (+0, 1 arg) from the call sites: receiver class unknown, pops inferred from the sibling.
// No filler bytes. Verified in the function lab (tests/lab/FUN_005ba090.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ba090(void* self, void* /*edx*/, void* blk, uint32_t n) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    uint8_t* const b = static_cast<uint8_t*>(blk);
    const uint32_t diff = rd<uint32_t>(b, 8) - n;
    uint8_t* result = b;
    uint32_t add;
    uint32_t neg;
    if (diff > 0x18u) {
        uint8_t* const rest = b + diff;
        wr<uint32_t>(b, 8, diff - 0x10);
        wr<uint32_t>(rest, 0xC, diff - 0x10);
        neg = 0u - n;
        add = n;
        wr<uint32_t>(rest, 8, neg);
        uint8_t* owner = static_cast<uint8_t*>(vcall<void*>(s + 0x1CC, 2, rd<uint32_t>(b, 8), 0u));
        if (owner == nullptr) {
            const uint32_t cnt = rd<uint32_t>(s, 0x1C4);
            if (cnt != 0) {
                wr<uint32_t>(s, 0x1C4, cnt - 1);
                owner = static_cast<uint8_t*>(rdp(s, 0x34 + (cnt - 1) * 4));
            } else {
                const uint32_t i = rd<uint32_t>(s, 0xA12C);
                owner = static_cast<uint8_t*>(rdp(s, 0x952C + i * 4));
                wr<uint32_t>(s, 0xA12C, i + 1);
                const uint32_t j = rd<uint32_t>(s, 0x5624);
                uint8_t* const node = static_cast<uint8_t*>(rdp(s, 0x4624 + j * 4));
                wr<uint32_t>(s, 0x5624, j + 1);
                wr<uint32_t>(node, 0xC, reinterpret_cast<uintptr_t>(owner));
                vcall<uint32_t>(s + 0x1EA, 0, node);
            }
            wr<uint32_t>(owner, 0xC, diff - 0x10);
            wr<uint32_t>(owner, 0x11, 0u);
            vcall<uint32_t>(s + 0x1CC, 0, owner);
        }
        wr<uint32_t>(b, 0x10, 0u);
        wr<uint32_t>(b, 0x14, rd<uint32_t>(owner, 0x11));
        wr<uint32_t>(owner, 0x11, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(b)));
        uint8_t* const next = static_cast<uint8_t*>(rdp(b, 0x14));
        if (next != nullptr) wr<uint32_t>(next, 0x10, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(b)));
        wr<uint32_t>(rest, n + 0x1C, neg);
        result = rest;
    } else {
        add = n + diff;
        neg = 0u - add;
        wr<uint32_t>(b, add + 0x1C, neg);
    }
    wr<uint32_t>(result, 8, neg);
    wr<uint32_t>(s, 0, rd<uint32_t>(s, 0) + add + 0x10);
    wr<uint8_t>(s, 0x1E9, 0);
    wr<uint32_t>(result, 4, rd<uint32_t>(s, 0x218));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(result));
}

} // namespace h2::impl
