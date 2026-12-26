// FUN_005dbe90 -- 0x005DBE90 -- scriptengine.cpp: step a tree iterator to the next node (in-order successor of a red-black style tree whose nodes keep the right child at +9,
// the left child at +5 and the parent at +1; [iterator] is the current node pointer).
//
//   uint32_t __thiscall FUN_005dbe90(void* it);       // plain RET, no stack argument (callers 0x005D6C24 ... `lea ecx,[esp+8] ; call`); EAX = the last node pointer loaded (see below)
//
//   node = [it];  r = [node+9];
//   if (r != 0) { [it] = r ; while ([r+5] != 0) { r = [[it]+5] ; [it] = r ; } return r ; }       // right child, then all the way left
//   p = [node+1];                                                                                  // no right child: climb while we are the right child of the parent
//   if (node == [p+9]) do { [it] = p ; p = [p+1] ; } while ([it] == [p+9]) ;
//   if ([[it]+9] != p) [it] = p ;                                                                  // the header-node special case: keep the iterator when its right child IS the parent
//   return p ;
//
// EAX at every RET is the last node pointer loaded into EAX (r on the descending paths, p on the climbing path); reproduced in full. The original starts the climbing loop with a
// `lea esp,[esp]` filler (alignment, executed on the fall-through: pad 005DBEB9, 7 bytes, executed).
// Verified in the function lab (tests/lab/FUN_005dbe90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall FUN_005dbe90(void* it, void* /*edx*/) {
    void* node = rdp(it, 0);
    void* r = rdp(node, 9);
    if (r != nullptr) {
        wr<uint32_t>(it, 0, (uint32_t)(uintptr_t)r);
        if (rdp(r, 5) == nullptr) return (uint32_t)(uintptr_t)r;
        do {
            r = rdp(rdp(it, 0), 5);
            wr<uint32_t>(it, 0, (uint32_t)(uintptr_t)r);
        } while (rdp(r, 5) != nullptr);
        return (uint32_t)(uintptr_t)r;
    }
    void* p = rdp(node, 1);
    if (node == rdp(p, 9)) {
        for (;;) {
            wr<uint32_t>(it, 0, (uint32_t)(uintptr_t)p);
            p = rdp(p, 1);
            if (rdp(it, 0) != rdp(p, 9)) break;
        }
    }
    if (rdp(rdp(it, 0), 9) != p) wr<uint32_t>(it, 0, (uint32_t)(uintptr_t)p);
    return (uint32_t)(uintptr_t)p;
}

} // namespace h2::impl
