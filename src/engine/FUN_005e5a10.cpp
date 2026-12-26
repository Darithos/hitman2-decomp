// FUN_005e5a10 -- 0x005E5A10 -- glacierhost.cpp: find the position of a value in an ordered tree (MSVC 6 std::map-like red-black tree, nodes linked through parent +1 / left +5 / right +9, the
// node's value pointer at +0x19, the head sentinel at [this+1] with its leftmost node at head+5): walk the tree in order from the leftmost node to the head; for each node whose value
// pointer v equals `key` (nodes are skipped when `mask` != 0 and (v->flags at +0x20 & mask) == 0), return the number of tested, non-equal nodes passed before it (`idx`), or -1 when the walk
// ends at the head.
//
//   uint32_t __thiscall FUN_005e5a10(void* this, uint32_t key, uint32_t mask);   // RET 8; EAX = idx (full register: `xor eax,eax ; inc eax`) or 0xFFFFFFFF (`or eax,-1`)
//
//   head = [this+1]; n = [head+5]; idx = 0;  if (n == head) return -1;
//   loop: v = [n+0x19];
//         if (mask == 0 || ([v+0x20] & mask) != 0) { if (v == key) return idx; ++idx; }
//         n = successor(n);  if (n == head) return -1;
//   successor: if ([n+9] != 0) { n = [n+9]; while ([n+5] != 0) n = [n+5]; }                       // leftmost of the right subtree
//              else { p = [n+1]; if (n == [p+9]) { do { n = p; p = [p+1]; } while (n == [p+9]); }  // climb while a right child
//                     if ([n+9] != p) n = p; }
//
// Padding inside the size: 005E5A5B nop (1) and 005E5A5C `lea esp,[esp]` (4) before the climb loop head (the original executes them when falling in; this version has no filler:
// pad 005E5A10(5 bytes at 005E5A5B, skipped)). No call, no global. Convention from the asm: ECX is read first (`mov esi,[ecx+1]`), two stack arguments, `ret 8`; no direct caller checked.
// Verified in the function lab (tests/lab/FUN_005e5a10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
inline uint32_t R32(uint32_t p, uintptr_t off) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), off); }
}

uint32_t __fastcall FUN_005e5a10(void* self, void* /*edx*/, uint32_t key, uint32_t mask) {
    const uint32_t head = h2::rd<uint32_t>(self, 1);
    uint32_t n = R32(head, 5);
    uint32_t idx = 0;
    if (n == head) return 0xFFFFFFFFu;
    do {
        const uint32_t v = R32(n, 0x19);
        if (mask == 0 || (R32(v, 0x20) & mask) != 0) {
            if (v == key) return idx;
            ++idx;
        }
        uint32_t r = R32(n, 9);
        if (r != 0) {
            n = r;
            for (uint32_t l = R32(n, 5); l != 0; l = R32(n, 5)) n = l;
        } else {
            uint32_t p = R32(n, 1);
            if (n == R32(p, 9)) {
                do {
                    n = p;
                    p = R32(p, 1);
                } while (n == R32(p, 9));
            }
            if (R32(n, 9) != p) n = p;
        }
    } while (n != head);
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
