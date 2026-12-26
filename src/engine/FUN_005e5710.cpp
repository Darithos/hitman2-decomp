// FUN_005e5710 -- 0x005E5710 -- (glacierhost) walk a red-black tree (std::map-like, header node at [this+1]) in order and sum 8 + 0x005E5770(value) over its nodes.
//
//   uint32_t __thiscall FUN_005e5710(void* this);   // plain RET, no stack args, ECX = this
//   Node layout (all unaligned dwords): parent +1, left +5, right +9, value +0x19.
//   hdr = [this+1]; n = hdr[+5] (leftmost); sum = 8;
//   while (n != hdr) {
//       sum += 0x005E5770(ECX = n[+0x19]);                       // __thiscall RET 0, only the sum uses the result
//       if (n.right) { n = n.right; while (n.left) n = n.left; }  // leftmost of the right subtree
//       else { p = n.parent; if (n == p.right) { do { n = p; p = p.parent; } while (n == p.right); }
//              if (n.right != p) n = p; }                         // standard in-order successor
//   }
//   return sum;                                                   // EAX = EDI = the sum
//
// pad 0x005E573E (2 bytes, `mov edi,edi`, executed: a loop-head filler) is reproduced by the C++ loop shape only, not by its bytes.
// Verified in the function lab (tests/lab/FUN_005e5710.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e5710(void* self, void* /*edx*/) {
    uint32_t hdr = h2::rd<uint32_t>(self, 1);
    uint32_t n = h2::rd<uint32_t>((void*)(uintptr_t)hdr, 5);
    uint32_t sum = 8;
    auto F = [](uint32_t node, uint32_t off) { return h2::rd<uint32_t>((void*)(uintptr_t)node, off); };
    if (n == hdr) return sum;
    do {
        sum += h2::callThis<uint32_t>(0x005E5770, (void*)(uintptr_t)F(n, 0x19));
        uint32_t r = F(n, 9);
        if (r != 0) {
            n = r;
            r = F(n, 5);
            while (r != 0) { n = r; r = F(n, 5); }
        } else {
            uint32_t p = F(n, 1);
            if (n == F(p, 9)) {
                do {
                    n = p;
                    p = F(p, 1);
                } while (n == F(p, 9));
            }
            if (F(n, 9) != p) n = p;
        }
    } while (n != h2::rd<uint32_t>(self, 1));
    return sum;
}

} // namespace h2::impl
