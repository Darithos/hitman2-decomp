// FUN_005b9210 -- 0x005B9210 -- the n-th node (0-based) of the singly linked list at this+0x24 (link at node+0x30), or 0 when the list is shorter.
//
//   void* __thiscall FUN_005b9210(void* this, uint32_t n);          // RET 4; vtable slot only (0x0065F5A8), no direct caller
//
//   node = [this+0x24] ;
//   if (n == 0) return node ;                                       // EAX = the head (all of EAX; 0 for an empty list)
//   do { --n ; if (!node) return 0 ; node = [node+0x30] ; } while (n != 0) ;       // the null test comes BEFORE the advance, so an n beyond the end gives 0; n is unsigned here (a
//   return node ;                                                   //   "negative" n runs until the list ends and also gives 0)
//
// Verified in the function lab (tests/lab/FUN_005b9210.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005b9210(void* self, void* /*edx*/, uint32_t n) {
    void* node = h2::rdp(self, 0x24);
    if (n == 0) return node;
    do {
        --n;
        if (!node) return nullptr;
        node = h2::rdp(node, 0x30);
    } while (n != 0);
    return node;
}

} // namespace h2::impl
