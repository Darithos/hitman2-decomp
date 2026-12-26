// FUN_005e2ec0 -- 0x005E2EC0 -- opaquetype_usertype.cpp: the red-black tree's node insertion (std::_Tree::_Insert(x, y, v)): link a new node holding v under y, then rebalance
// (red-black fix-up loop with one rotation inlined), count it and return {node}.
//
//   iterator* __thiscall FUN_005e2ec0(void* this, iterator* out, node* x, node* y, range* v);   // RET 0x10; ECX = this = {+0 head node, +4 count}
//
//   node layout (packed, byte offsets): +0 colour byte (0 red, 1 black), +1 parent, +5 left, +9 right, +0xD key {start, end}; head+1 = root, head+5 / head+9 = leftmost / rightmost.
//   if (y == head || x || 0x005DD350(ecx = v[0], edx = v[4], [y+0xD], [y+0x11]) < 0) {      // insert as the LEFT child
//       n = 0x005DE360(1) (ECX = this); 0x005E3250(ecx = n+0xD, edx = v) (copy the key); [y+5] = n;
//       h = [this]; if (y == h) { [h+1] = n; [[this]+9] = n; } else if (y == [h+5]) [h+5] = n;
//   } else {                                                                                   // insert as the RIGHT child
//       n = 0x005C9380(0x1D) (ECX = this); 0x005E3250(ecx = n+0xD, edx = v); [y+9] = n; h = [this]; if (y == [h+9]) [h+9] = n;
//   }
//   [n+1] = y; [n+5] = 0; [n+9] = 0; root = &[[this]+1]; n.colour = red;
//   for (x = n; x != *root && [x+1].colour == red; ) {                                        // red-black fix-up
//       p = [x+1]; g = [p+1];
//       if (p == [g+5]) { u = [g+9];                                                            // parent is a left child
//           if (u && u.colour == red) { p.colour = black; u.colour = black; [[x+1]+1].colour = red; x = [[x+1]+1]; continue; }
//           if (x == [p+9]) { x = p; rotate_left(x) (inlined, below); }
//           [x+1].colour = black; [[x+1]+1].colour = red; 0x005DE310(ecx = [[x+1]+1], edx = root) (rotate right);
//       } else { u = [g+5];                                                                     // parent is a right child
//           if (u && u.colour == red) { same recolouring as above; continue; }
//           if (x == [p+5]) { x = p; 0x005DE310(ecx = x, edx = root) (rotate right); }
//           [x+1].colour = black; [[x+1]+1].colour = red; 0x005DE2C0(ecx = [[x+1]+1], edx = root) (rotate left);
//       }
//   }
//   (*root).colour = black; [this+4]++; *out = n; return out;
// EAX = out (full).
//
// Written as C++ (the fix-up loop as a loop; every pointer re-read from memory where the original re-reads it). The callees 0x005DD350 (ECX, EDX + two stack args, RET 8),
// 0x005E3250, 0x005DE310 and 0x005DE2C0 (ECX, EDX, RET) take TRUE register inputs: they are called as __fastcall functions through h2::resolveCall (the compiler loads ECX and
// EDX right at the call; the original never reads EDX after a call, every use reloads it). 0x005DE360 and 0x005C9380 are RET 4 with one stack argument; the original loads
// ECX = this before both, so they are called as __thiscall. No callee result reaches EAX. No global touched. Size 402; no padding inside.
// Coverage: +0x119 (`mov [ecx+9],eax`, the inlined rotation's "p is the right child of its parent" store) is not driven: the rotation runs only when p == [g+5] was
// just tested (+0xB6) and q = [x+1] is still g, so `cmp esi,[ecx+5]` (+0x10F) can fail only if one of the stores in between ([p+9], [c+1], [a+1]) overwrote [g+5],
// i.e. only for overlapping (misaligned) nodes, a = g+4; the next colour store then corrupts g's parent pointer. Kept as written.
// Sibling of FUN_005de120 0x005DE120 (set 005DE120: the same instruction sequence, only the operands at +0x41, +0x67 differ),
// generated from it by script.
// Verified in the function lab (tests/lab/FUN_005e2ec0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e2ec0(void* self, void* /*edx*/, void* out, uint32_t x, uint32_t y, void* v) {
    typedef int(__fastcall * CmpFn)(uint32_t, uint32_t, uint32_t, uint32_t);
    typedef void(__fastcall * RegFn)(uint32_t, uint32_t);
    auto P = [](uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); };
    const uint32_t vAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(v));

    bool left = (y == h2::rd<uint32_t>(self, 0)) || (x != 0);
    if (!left) {
        const uint32_t yb = h2::rd<uint32_t>(P(y), 0x11);
        const uint32_t ya = h2::rd<uint32_t>(P(y), 0xD);
        const uint32_t k1 = h2::rd<uint32_t>(v, 4);
        const uint32_t k0 = h2::rd<uint32_t>(v, 0);
        left = reinterpret_cast<CmpFn>(h2::resolveCall(0x005DD350))(k0, k1, ya, yb) < 0;
    }
    uint32_t n;
    if (left) {
        n = h2::callThis<uint32_t>(0x005DE360, self, 1u);
        reinterpret_cast<RegFn>(h2::resolveCall(0x005E3250))(n + 0xD, vAddr);
        h2::wr<uint32_t>(P(y), 5, n);
        const uint32_t h = h2::rd<uint32_t>(self, 0);
        if (y == h) {
            h2::wr<uint32_t>(P(h), 1, n);
            h2::wr<uint32_t>(P(h2::rd<uint32_t>(self, 0)), 9, n);
        } else if (y == h2::rd<uint32_t>(P(h), 5)) {
            h2::wr<uint32_t>(P(h), 5, n);
        }
    } else {
        n = h2::callThis<uint32_t>(0x005C9380, self, 0x1Du);
        reinterpret_cast<RegFn>(h2::resolveCall(0x005E3250))(n + 0xD, vAddr);
        h2::wr<uint32_t>(P(y), 9, n);
        const uint32_t h = h2::rd<uint32_t>(self, 0);
        if (y == h2::rd<uint32_t>(P(h), 9)) h2::wr<uint32_t>(P(h), 9, n);
    }
    h2::wr<uint32_t>(P(n), 1, y);
    h2::wr<uint32_t>(P(n), 5, 0u);
    h2::wr<uint32_t>(P(n), 9, 0u);
    const uint32_t root = h2::rd<uint32_t>(self, 0) + 1;          // address of the head's parent field = the root pointer
    h2::wr<uint8_t>(P(n), 0, 0);

    uint32_t cur = n;
    while (cur != h2::rd<uint32_t>(P(root), 0)) {
        const uint32_t p = h2::rd<uint32_t>(P(cur), 1);
        if (h2::rd<uint8_t>(P(p), 0) != 0) break;
        const uint32_t g = h2::rd<uint32_t>(P(p), 1);
        uint32_t u = h2::rd<uint32_t>(P(g), 5);
        bool recolour;
        if (p == u) {                                                // parent is a left child
            u = h2::rd<uint32_t>(P(g), 9);
            recolour = (u != 0 && h2::rd<uint8_t>(P(u), 0) == 0);
            if (!recolour) {
                if (cur == h2::rd<uint32_t>(P(p), 9)) {
                    cur = p;                                         // rotate_left(cur), inlined by the original
                    const uint32_t a = h2::rd<uint32_t>(P(cur), 9);
                    h2::wr<uint32_t>(P(cur), 9, h2::rd<uint32_t>(P(a), 5));
                    const uint32_t c = h2::rd<uint32_t>(P(a), 5);
                    if (c != 0) h2::wr<uint32_t>(P(c), 1, cur);
                    h2::wr<uint32_t>(P(a), 1, h2::rd<uint32_t>(P(cur), 1));
                    if (cur == h2::rd<uint32_t>(P(root), 0)) {
                        h2::wr<uint32_t>(P(root), 0, a);
                    } else {
                        const uint32_t q = h2::rd<uint32_t>(P(cur), 1);
                        if (cur == h2::rd<uint32_t>(P(q), 5)) h2::wr<uint32_t>(P(q), 5, a);
                        else h2::wr<uint32_t>(P(q), 9, a);
                    }
                    h2::wr<uint32_t>(P(a), 5, cur);
                    h2::wr<uint32_t>(P(cur), 1, a);
                }
                h2::wr<uint8_t>(P(h2::rd<uint32_t>(P(cur), 1)), 0, 1);
                h2::wr<uint8_t>(P(h2::rd<uint32_t>(P(h2::rd<uint32_t>(P(cur), 1)), 1)), 0, 0);
                reinterpret_cast<RegFn>(h2::resolveCall(0x005DE310))(h2::rd<uint32_t>(P(h2::rd<uint32_t>(P(cur), 1)), 1), root);
                continue;
            }
        } else {                                                     // parent is a right child (u = the left uncle)
            recolour = (u != 0 && h2::rd<uint8_t>(P(u), 0) == 0);
            if (!recolour) {
                if (cur == h2::rd<uint32_t>(P(p), 5)) {
                    cur = p;
                    reinterpret_cast<RegFn>(h2::resolveCall(0x005DE310))(cur, root);
                }
                h2::wr<uint8_t>(P(h2::rd<uint32_t>(P(cur), 1)), 0, 1);
                h2::wr<uint8_t>(P(h2::rd<uint32_t>(P(h2::rd<uint32_t>(P(cur), 1)), 1)), 0, 0);
                reinterpret_cast<RegFn>(h2::resolveCall(0x005DE2C0))(h2::rd<uint32_t>(P(h2::rd<uint32_t>(P(cur), 1)), 1), root);
                continue;
            }
        }
        h2::wr<uint8_t>(P(p), 0, 1);                                 // red uncle: recolour and move up two levels
        h2::wr<uint8_t>(P(u), 0, 1);
        h2::wr<uint8_t>(P(h2::rd<uint32_t>(P(h2::rd<uint32_t>(P(cur), 1)), 1)), 0, 0);
        cur = h2::rd<uint32_t>(P(h2::rd<uint32_t>(P(cur), 1)), 1);
    }
    h2::wr<uint8_t>(P(h2::rd<uint32_t>(P(root), 0)), 0, 1);
    h2::wr<uint32_t>(self, 4, h2::rd<uint32_t>(self, 4) + 1);
    h2::wr<uint32_t>(out, 0, n);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
}

} // namespace h2::impl
